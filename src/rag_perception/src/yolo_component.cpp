#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <ament_index_cpp/get_package_share_directory.hpp>
#include <opencv2/opencv.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <realsense2_camera_msgs/msg/rgbd.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <std_msgs/msg/bool.hpp>

#include "rag_perception/depth_utils.hpp"
#include "rag_perception/yolo_ov.hpp"
#include "robot_msgs/msg/detection2_d.hpp"
#include "robot_msgs/msg/detection2_d_array.hpp"

namespace rag_perception
{
namespace
{
std::string resolve_model_path(const std::string & p)
{
  namespace fs = std::filesystem;
  if (fs::exists(p)) {
    return p;
  }
  const auto pkg_p = fs::path(ament_index_cpp::get_package_share_directory("rag_perception")) / "models" / p;
  if (fs::exists(pkg_p)) {
    return pkg_p.string();
  }
  return p;
}

double stamp_sec(const builtin_interfaces::msg::Time & t)
{
  return t.sec + t.nanosec * 1e-9;
}
}  // namespace

class YoloComponent : public rclcpp::Node
{
public:
  explicit YoloComponent(const rclcpp::NodeOptions & options)
  : Node("yolo_perception", options)
  {
    const std::string raw_model = declare_parameter<std::string>("model_path", "yolov8n-seg_openvino_model");
    const std::string model_path = resolve_model_path(raw_model);
    const auto cls_param = declare_parameter<std::vector<int64_t>>("target_class_ids", {-1});
    for (int64_t c : cls_param) {
      if (c >= 0) {
        target_classes_.push_back(static_cast<int>(c));
      }
    }
    if (std::find(cls_param.begin(), cls_param.end(), -1) != cls_param.end()) {
      target_classes_.clear();
    }

    const int imgsz = declare_parameter<int>("imgsz", 640);
    const std::string device = declare_parameter<std::string>("device", "CPU");
    conf_th_ = static_cast<float>(declare_parameter<double>("conf", 0.30));
    iou_th_ = static_cast<float>(declare_parameter<double>("iou", 0.45));
    depth_scale_ = static_cast<float>(declare_parameter<double>("depth_scale", 0.001));
    min_depth_ = static_cast<float>(declare_parameter<double>("min_depth_m", 0.10));
    max_depth_ = static_cast<float>(declare_parameter<double>("max_depth_m", 5.0));
    near_band_ = static_cast<float>(declare_parameter<double>("near_band_m", 0.08));
    min_px_ = declare_parameter<int>("min_depth_px", 10);
    sync_slop_s_ = declare_parameter<double>("sync_slop_ms", 5.0) * 1e-3;
    use_infra_ = declare_parameter<bool>("use_infra", true);
    enabled_ = declare_parameter<bool>("auto_start", true);
    debug_image_ = declare_parameter<bool>("debug_image", true);

    const auto rgbd_topic = declare_parameter<std::string>("rgbd_topic", "/camera/camera/rgbd");
    const auto infra_topic = declare_parameter<std::string>("infra_topic", "/camera/camera/infra1/image_rect_raw");
    const auto depth_topic = declare_parameter<std::string>("depth_topic", "/camera/camera/depth/image_rect_raw");
    const auto info_topic = declare_parameter<std::string>(
      "camera_info_topic",
      use_infra_ ? "/camera/camera/infra1/camera_info" : "/camera/camera/color/camera_info");
    const auto det_topic = declare_parameter<std::string>("detection_topic", "/perception/detections");
    const auto en_topic = declare_parameter<std::string>("enable_topic", "/perception/enable");

    RCLCPP_INFO(get_logger(), "Loading OpenVINO model: %s (device=%s, mode=%s)",
      model_path.c_str(), device.c_str(), use_infra_ ? "infra1+depth" : "rgbd");
    yolo_ = std::make_unique<YoloOpenVINO>(model_path, device, imgsz);
    RCLCPP_INFO(get_logger(), "Model ready: %dx%d seg=%s",
      yolo_->net_w(), yolo_->net_h(), yolo_->has_seg() ? "true" : "false");

    pub_det_ = create_publisher<robot_msgs::msg::Detection2DArray>(det_topic, 10);
    if (debug_image_) {
      pub_dbg_ = create_publisher<sensor_msgs::msg::Image>("~/debug_image", 1);
    }

    auto sensor_qos = rclcpp::SensorDataQoS().keep_last(4);
    if (use_infra_) {
      sub_infra_ = create_subscription<sensor_msgs::msg::Image>(
        infra_topic, sensor_qos,
        [this](sensor_msgs::msg::Image::ConstSharedPtr msg) {infra_cb(std::move(msg));});
      sub_depth_ = create_subscription<sensor_msgs::msg::Image>(
        depth_topic, sensor_qos,
        [this](sensor_msgs::msg::Image::ConstSharedPtr msg) {depth_cb(std::move(msg));});
    } else {
      sub_rgbd_ = create_subscription<realsense2_camera_msgs::msg::RGBD>(
        rgbd_topic, sensor_qos,
        [this](realsense2_camera_msgs::msg::RGBD::ConstSharedPtr msg) {rgbd_cb(std::move(msg));});
    }
    sub_info_ = create_subscription<sensor_msgs::msg::CameraInfo>(
      info_topic, sensor_qos,
      [this](sensor_msgs::msg::CameraInfo::ConstSharedPtr msg) {info_cb(*msg);});
    sub_en_ = create_subscription<std_msgs::msg::Bool>(
      en_topic, 1,
      [this](std_msgs::msg::Bool::ConstSharedPtr msg) {enabled_ = msg->data;});

    worker_ = std::thread([this]() {run();});
  }

  ~YoloComponent() override
  {
    {
      std::lock_guard<std::mutex> lk(mtx_);
      alive_ = false;
    }
    cv_.notify_all();
    if (worker_.joinable()) {
      worker_.join();
    }
  }

private:
  struct Intrinsics { double fx, fy, cx, cy; int w, h; };
  struct FramePair {
    realsense2_camera_msgs::msg::RGBD::ConstSharedPtr rgbd;
    sensor_msgs::msg::Image::ConstSharedPtr color;
    sensor_msgs::msg::Image::ConstSharedPtr depth;
    bool has_data() const {return rgbd != nullptr || (color != nullptr && depth != nullptr);}
  };

  void warn_once(const std::string & key, const std::string & text)
  {
    if (warned_.insert(key).second) {
      RCLCPP_WARN(get_logger(), "%s", text.c_str());
    }
  }

  void info_cb(const sensor_msgs::msg::CameraInfo & msg)
  {
    if (!has_intr_ && msg.k[0] > 0.0) {
      intr_ = Intrinsics{msg.k[0], msg.k[4], msg.k[2], msg.k[5],
        static_cast<int>(msg.width), static_cast<int>(msg.height)};
      has_intr_ = true;
      RCLCPP_INFO(get_logger(), "CameraInfo: fx=%.1f fy=%.1f cx=%.1f cy=%.1f (%dx%d)",
        intr_.fx, intr_.fy, intr_.cx, intr_.cy, intr_.w, intr_.h);
    }
  }

  void rgbd_cb(realsense2_camera_msgs::msg::RGBD::ConstSharedPtr msg)
  {
    if (!has_intr_ && msg->rgb_camera_info.k[0] > 0.0) {
      info_cb(msg->rgb_camera_info);
    }
    if (!enabled_) {
      return;
    }
    {
      std::lock_guard<std::mutex> lk(mtx_);
      latest_ = FramePair{std::move(msg), nullptr, nullptr};
    }
    cv_.notify_one();
  }

  void infra_cb(sensor_msgs::msg::Image::ConstSharedPtr msg)
  {
    if (!enabled_) {
      return;
    }
    std::lock_guard<std::mutex> lk(mtx_);
    infra_buf_.push_back(std::move(msg));
    if (infra_buf_.size() > 8) {
      infra_buf_.pop_front();
    }
    try_match_locked();
  }

  void depth_cb(sensor_msgs::msg::Image::ConstSharedPtr msg)
  {
    if (!enabled_) {
      return;
    }
    std::lock_guard<std::mutex> lk(mtx_);
    depth_buf_.push_back(std::move(msg));
    if (depth_buf_.size() > 8) {
      depth_buf_.pop_front();
    }
    try_match_locked();
  }

  void try_match_locked()
  {
    for (int i = static_cast<int>(infra_buf_.size()) - 1; i >= 0; --i) {
      const double ti = stamp_sec(infra_buf_[i]->header.stamp);
      for (int j = static_cast<int>(depth_buf_.size()) - 1; j >= 0; --j) {
        const double td = stamp_sec(depth_buf_[j]->header.stamp);
        if (std::abs(ti - td) <= sync_slop_s_) {
          latest_ = FramePair{nullptr, infra_buf_[i], depth_buf_[j]};
          infra_buf_.erase(infra_buf_.begin(), infra_buf_.begin() + i + 1);
          depth_buf_.erase(depth_buf_.begin(), depth_buf_.begin() + j + 1);
          cv_.notify_one();
          return;
        }
      }
    }
  }

  void run()
  {
    while (true) {
      FramePair job;
      {
        std::unique_lock<std::mutex> lk(mtx_);
        cv_.wait(lk, [this]() {return !alive_ || latest_.has_data();});
        if (!alive_) {
          return;
        }
        job = std::move(latest_);
        latest_ = FramePair{};
      }
      if (job.rgbd != nullptr) {
        process_pair(job.rgbd->rgb, job.rgbd->depth);
      } else {
        process_pair(*job.color, *job.depth);
      }
    }
  }

  void process_pair(const sensor_msgs::msg::Image & color_msg, const sensor_msgs::msg::Image & depth_msg)
  {
    if (!has_intr_) {
      warn_once("no_intr", "Waiting for CameraInfo...");
      return;
    }
    const auto t0 = std::chrono::steady_clock::now();

    const int h = static_cast<int>(color_msg.height);
    const int w = static_cast<int>(color_msg.width);
    const bool is_mono = (color_msg.encoding == "mono8" || color_msg.encoding == "8UC1");
    const bool is_rgb = (color_msg.encoding == "rgb8");
    const cv::Mat img(h, w, is_mono ? CV_8UC1 : CV_8UC3,
      const_cast<uint8_t *>(color_msg.data.data()), color_msg.step);

    const int dh = static_cast<int>(depth_msg.height);
    const int dw = static_cast<int>(depth_msg.width);
    cv::Mat depth_m;
    if (depth_msg.encoding == "16UC1") {
      const cv::Mat d16(dh, dw, CV_16UC1,
        const_cast<uint8_t *>(depth_msg.data.data()), depth_msg.step);
      d16.convertTo(depth_m, CV_32FC1, depth_scale_);
    } else {
      depth_m = cv::Mat(dh, dw, CV_32FC1,
        const_cast<uint8_t *>(depth_msg.data.data()), depth_msg.step);
    }
    if (depth_m.rows != h || depth_m.cols != w) {
      warn_once("shape", "Resizing depth to match image size");
      cv::resize(depth_m, depth_m, cv::Size(w, h), 0, 0, cv::INTER_NEAREST);
    }

    const auto dets = yolo_->infer(img, is_rgb, conf_th_, iou_th_, target_classes_);

    auto out = std::make_unique<robot_msgs::msg::Detection2DArray>();
    out->header = color_msg.header;
    const double stamp_s = stamp_sec(color_msg.header.stamp);
    const double now_s = now().seconds();
    if (stamp_s <= 0.0 || std::abs(now_s - stamp_s) > 1.0) {
      warn_once("stamp", "Invalid/skewed image stamp; falling back to node clock");
      out->header.stamp = now();
    }

    const bool draw = (pub_dbg_ && pub_dbg_->get_subscription_count() > 0);
    cv::Mat vis;
    if (draw) {
      if (is_mono) {
        cv::cvtColor(img, vis, cv::COLOR_GRAY2BGR);
      } else if (is_rgb) {
        cv::cvtColor(img, vis, cv::COLOR_RGB2BGR);
      } else {
        vis = img.clone();
      }
    }

    for (const auto & d : dets) {
      ExtractResult er;
      if (!d.mask.empty()) {
        er = extract_from_mask_roi(depth_m, d.mask, d.mask_roi, min_depth_, max_depth_, near_band_, min_px_);
      } else {
        er = extract_from_box(depth_m, d.box, min_depth_, max_depth_, 0.5f, near_band_, min_px_);
      }
      if (!er.valid_geom) {
        continue;
      }

      const double u_info = er.px * static_cast<double>(intr_.w) / w;
      const double v_info = er.py * static_cast<double>(intr_.h) / h;

      robot_msgs::msg::Detection2D m;
      m.class_id = d.class_id;
      m.conf = d.conf;
      m.xn = static_cast<float>((u_info - intr_.cx) / intr_.fx);
      m.yn = static_cast<float>((v_info - intr_.cy) / intr_.fy);
      m.depth_m = er.depth_m;
      m.yaw_img = er.yaw_img;
      out->detections.push_back(m);

      if (draw) {
        cv::rectangle(vis, d.box, cv::Scalar(0, 255, 0), 2);
        cv::circle(vis, cv::Point(static_cast<int>(er.px), static_cast<int>(er.py)),
          4, cv::Scalar(0, 0, 255), -1);
        char buf[32];
        if (std::isfinite(er.depth_m)) {
          std::snprintf(buf, sizeof(buf), "c%d %.2fm", d.class_id, er.depth_m);
        } else {
          std::snprintf(buf, sizeof(buf), "c%d NaN", d.class_id);
        }
        cv::putText(vis, buf, cv::Point(static_cast<int>(d.box.x), std::max(15, static_cast<int>(d.box.y) - 5)),
          cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 1);
      }
    }

    const auto t1 = std::chrono::steady_clock::now();
    out->infer_ms = std::chrono::duration<float, std::milli>(t1 - t0).count();
    pub_det_->publish(std::move(out));

    if (draw) {
      auto img_msg = std::make_unique<sensor_msgs::msg::Image>();
      img_msg->header = color_msg.header;
      img_msg->height = vis.rows;
      img_msg->width = vis.cols;
      img_msg->encoding = "bgr8";
      img_msg->step = static_cast<uint32_t>(vis.cols * 3);
      img_msg->data.resize(vis.total() * 3);
      std::memcpy(img_msg->data.data(), vis.data, img_msg->data.size());
      pub_dbg_->publish(std::move(img_msg));
    }
  }

  std::unique_ptr<YoloOpenVINO> yolo_;
  std::vector<int> target_classes_;
  float conf_th_, iou_th_, depth_scale_, min_depth_, max_depth_, near_band_;
  int min_px_;
  double sync_slop_s_;
  bool use_infra_{true}, enabled_{true}, debug_image_{true}, has_intr_{false};
  Intrinsics intr_{};
  std::set<std::string> warned_;

  rclcpp::Publisher<robot_msgs::msg::Detection2DArray>::SharedPtr pub_det_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_dbg_;
  rclcpp::Subscription<realsense2_camera_msgs::msg::RGBD>::SharedPtr sub_rgbd_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr sub_infra_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr sub_depth_;
  rclcpp::Subscription<sensor_msgs::msg::CameraInfo>::SharedPtr sub_info_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr sub_en_;

  std::mutex mtx_;
  std::condition_variable cv_;
  std::deque<sensor_msgs::msg::Image::ConstSharedPtr> infra_buf_;
  std::deque<sensor_msgs::msg::Image::ConstSharedPtr> depth_buf_;
  FramePair latest_;
  bool alive_{true};
  std::thread worker_;
};
}  // namespace rag_perception

RCLCPP_COMPONENTS_REGISTER_NODE(rag_perception::YoloComponent)
