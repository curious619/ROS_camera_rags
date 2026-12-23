#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>

#include <Eigen/Dense>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>
#include <std_msgs/msg/u_int32.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include <visualization_msgs/msg/marker_array.hpp>

#include "robot_msgs/msg/detection2_d_array.hpp"
#include "robot_msgs/msg/target_object.hpp"
#include "robot_msgs/msg/target_object_array.hpp"
#include "target_mapper/ray_plane.hpp"
#include "target_mapper/static_map.hpp"

namespace target_mapper
{
namespace
{
Eigen::Isometry3d tf_to_eigen(const geometry_msgs::msg::TransformStamped & tf)
{
  Eigen::Isometry3d T = Eigen::Isometry3d::Identity();
  T.translation() << tf.transform.translation.x, tf.transform.translation.y, tf.transform.translation.z;
  const Eigen::Quaterniond q(
    tf.transform.rotation.w, tf.transform.rotation.x,
    tf.transform.rotation.y, tf.transform.rotation.z);
  T.linear() = q.normalized().toRotationMatrix();
  return T;
}
}  // namespace

class MapperComponent : public rclcpp::Node
{
public:
  explicit MapperComponent(const rclcpp::NodeOptions & options)
  : Node("target_mapper", options),
    tf_buffer_(get_clock()),
    tf_listener_(tf_buffer_)
  {
    odom_frame_ = declare_parameter<std::string>("odom_frame", "odom");
    base_frame_ = declare_parameter<std::string>("base_frame", "base_link");
    const auto det_topic = declare_parameter<std::string>("detection_topic", "/perception/detections");
    const auto target_topic = declare_parameter<std::string>("targets_topic", "/mapper/targets");
    const auto picked_topic = declare_parameter<std::string>("mark_picked_topic", "/mapper/mark_picked");

    rag_radius_m_ = declare_parameter<double>("rag_radius_m", 0.025);
    floor_z_m_ = declare_parameter<double>("floor_z_m", 0.0);
    max_floor_err_m_ = declare_parameter<double>("max_floor_err_m", 0.25);
    max_range_m_ = declare_parameter<double>("max_range_m", 4.0);
    use_ray_fallback_ = declare_parameter<bool>("use_ray_plane_fallback", true);
    tf_latest_fallback_ = declare_parameter<bool>("tf_latest_fallback", true);
    const double publish_hz = declare_parameter<double>("publish_hz", 50.0);

    StaticTargetMap::Options opt;
    opt.match_radius_m = declare_parameter<double>("match_radius_m", 0.30);
    opt.min_hits = static_cast<uint32_t>(declare_parameter<int>("min_hits", 2));
    opt.forget_s = declare_parameter<double>("forget_s", 30.0);
    opt.sigma_xy0 = declare_parameter<double>("sigma_xy0", 0.02);
    opt.sigma_xy_per_m = declare_parameter<double>("sigma_xy_per_m", 0.04);
    map_.set_options(opt);

    pub_targets_ = create_publisher<robot_msgs::msg::TargetObjectArray>(target_topic, 10);
    pub_markers_ = create_publisher<visualization_msgs::msg::MarkerArray>("~/markers", 10);

    sub_det_ = create_subscription<robot_msgs::msg::Detection2DArray>(
      det_topic, 10,
      [this](robot_msgs::msg::Detection2DArray::ConstSharedPtr msg) {det_cb(*msg);});
    sub_picked_ = create_subscription<std_msgs::msg::UInt32>(
      picked_topic, 10,
      [this](std_msgs::msg::UInt32::ConstSharedPtr msg) {
        std::lock_guard<std::mutex> lk(mtx_);
        map_.mark_picked(msg->data);
      });
    srv_reset_ = create_service<std_srvs::srv::Trigger>(
      "~/reset",
      [this](const std::shared_ptr<std_srvs::srv::Trigger::Request>,
      std::shared_ptr<std_srvs::srv::Trigger::Response> res) {
        std::lock_guard<std::mutex> lk(mtx_);
        map_.reset();
        res->success = true;
        res->message = "map reset";
      });

    timer_ = create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(1.0 / std::max(1.0, publish_hz))),
      [this]() {publish_tick();});
  }

private:
  bool lookup_tf(
    const std::string & target, const std::string & source,
    const tf2::TimePoint & t, Eigen::Isometry3d & out)
  {
    try {
      const auto tf = tf_buffer_.lookupTransform(target, source, t, std::chrono::milliseconds(20));
      out = tf_to_eigen(tf);
      return true;
    } catch (const tf2::TransformException & ex) {
      if (tf_latest_fallback_ && t != tf2::TimePointZero) {
        try {
          const auto tf = tf_buffer_.lookupTransform(target, source, tf2::TimePointZero);
          out = tf_to_eigen(tf);
          RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
            "Using latest TF (%s<-%s): %s", target.c_str(), source.c_str(), ex.what());
          return true;
        } catch (const tf2::TransformException &) {
        }
      }
      RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 2000,
        "TF failed (%s<-%s): %s", target.c_str(), source.c_str(), ex.what());
      return false;
    }
  }

  void det_cb(const robot_msgs::msg::Detection2DArray & msg)
  {
    if (msg.detections.empty() || msg.header.frame_id.empty()) {
      return;
    }
    const tf2::TimePoint t_frame(
      std::chrono::seconds(msg.header.stamp.sec) +
      std::chrono::nanoseconds(msg.header.stamp.nanosec));
    Eigen::Isometry3d T_odom_cam;
    if (!lookup_tf(odom_frame_, msg.header.frame_id, t_frame, T_odom_cam)) {
      return;
    }

    const double plane_z = floor_z_m_ + rag_radius_m_;
    const double now_s = now().seconds();
    std::lock_guard<std::mutex> lk(mtx_);

    for (const auto & d : msg.detections) {
      Eigen::Vector3d p_odom;
      double depth_est = d.depth_m;
      const bool has_depth = std::isfinite(d.depth_m) && d.depth_m > 0.15f && d.depth_m < max_range_m_;

      if (has_depth) {
        const Eigen::Vector3d p_cam(
          static_cast<double>(d.xn) * d.depth_m,
          static_cast<double>(d.yn) * d.depth_m,
          static_cast<double>(d.depth_m));
        const Eigen::Vector3d ray_dir = p_cam.normalized();
        const Eigen::Vector3d p_center_cam = p_cam + rag_radius_m_ * ray_dir;
        p_odom = T_odom_cam * p_center_cam;
        if (std::abs(p_odom.z() - plane_z) > max_floor_err_m_) {
          continue;
        }
      } else if (use_ray_fallback_) {
        if (!intersect_ray_with_z_plane(T_odom_cam, d.xn, d.yn, plane_z, max_range_m_, p_odom)) {
          continue;
        }
        depth_est = (p_odom - T_odom_cam.translation()).norm();
      } else {
        continue;
      }

      double yaw_odom = 0.0;
      bool has_yaw = (std::abs(d.yaw_img) > 1e-6f);
      Eigen::Vector3d p1_odom;
      if (use_ray_fallback_ &&
        intersect_ray_with_z_plane(
          T_odom_cam,
          d.xn + 0.02 * std::cos(d.yaw_img),
          d.yn + 0.02 * std::sin(d.yaw_img),
          plane_z, max_range_m_, p1_odom))
      {
        const Eigen::Vector3d p0 = p_odom;
        if (intersect_ray_with_z_plane(T_odom_cam, d.xn, d.yn, plane_z, max_range_m_, p1_odom)) {
          // reuse p1_odom as p0, recompute p1
          Eigen::Vector3d p1b;
          intersect_ray_with_z_plane(
            T_odom_cam,
            d.xn + 0.02 * std::cos(d.yaw_img),
            d.yn + 0.02 * std::sin(d.yaw_img),
            plane_z, max_range_m_, p1b);
          yaw_odom = std::atan2(p1b.y() - p1_odom.y(), p1b.x() - p1_odom.x());
          has_yaw = true;
        } else {
          (void)p0;
        }
      } else if (has_yaw) {
        const Eigen::Vector3d dir_cam(std::cos(d.yaw_img), std::sin(d.yaw_img), 0.0);
        const Eigen::Vector3d dir_odom = T_odom_cam.linear() * dir_cam;
        yaw_odom = std::atan2(dir_odom.y(), dir_odom.x());
      }

      map_.update(p_odom.x(), p_odom.y(), p_odom.z(), yaw_odom, has_yaw, depth_est, now_s);
    }
  }

  void publish_tick()
  {
    const double now_s = now().seconds();
    Eigen::Isometry3d T_base_odom;
    if (!lookup_tf(base_frame_, odom_frame_, tf2::TimePointZero, T_base_odom)) {
      return;
    }

    std::vector<TargetEntry> snapshot;
    uint32_t min_hits = 2;
    {
      std::lock_guard<std::mutex> lk(mtx_);
      map_.prune(now_s);
      snapshot = map_.entries();
      min_hits = map_.min_hits();
    }

    const rclcpp::Time stamp = now();
    auto out = std::make_unique<robot_msgs::msg::TargetObjectArray>();
    out->header.stamp = stamp;
    out->header.frame_id = base_frame_;

    for (const auto & e : snapshot) {
      const Eigen::Vector3d p_base = T_base_odom * Eigen::Vector3d(e.x, e.y, e.z);
      const double yw = e.yaw();
      const Eigen::Vector3d dir_base = T_base_odom.linear() * Eigen::Vector3d(std::cos(yw), std::sin(yw), 0.0);

      robot_msgs::msg::TargetObject obj;
      obj.id = e.id;
      if (e.picked) {
        obj.status = robot_msgs::msg::TargetObject::STATUS_PICKED;
      } else if (e.hits >= min_hits) {
        obj.status = robot_msgs::msg::TargetObject::STATUS_CONFIRMED;
      } else {
        obj.status = robot_msgs::msg::TargetObject::STATUS_TENTATIVE;
      }
      obj.position.x = p_base.x();
      obj.position.y = p_base.y();
      obj.position.z = p_base.z();
      obj.yaw = static_cast<float>(std::atan2(dir_base.y(), dir_base.x()));
      obj.hits = e.hits;
      out->targets.push_back(obj);
    }
    pub_targets_->publish(std::move(out));

    if (pub_markers_->get_subscription_count() > 0) {
      auto ma = std::make_unique<visualization_msgs::msg::MarkerArray>();
      visualization_msgs::msg::Marker del;
      del.action = visualization_msgs::msg::Marker::DELETEALL;
      ma->markers.push_back(del);

      for (const auto & e : snapshot) {
        visualization_msgs::msg::Marker m;
        m.header.stamp = stamp;
        m.header.frame_id = odom_frame_;
        m.ns = "rags";
        m.id = static_cast<int>(e.id);
        m.type = visualization_msgs::msg::Marker::CYLINDER;
        m.action = visualization_msgs::msg::Marker::ADD;
        m.pose.position.x = e.x;
        m.pose.position.y = e.y;
        m.pose.position.z = e.z;
        const double half_yaw = 0.5 * e.yaw();
        const Eigen::Quaterniond q(
          Eigen::AngleAxisd(e.yaw(), Eigen::Vector3d::UnitZ()) *
          Eigen::AngleAxisd(M_PI_2, Eigen::Vector3d::UnitY()));
        (void)half_yaw;
        m.pose.orientation.w = q.w();
        m.pose.orientation.x = q.x();
        m.pose.orientation.y = q.y();
        m.pose.orientation.z = q.z();
        m.scale.x = rag_radius_m_ * 2.0;
        m.scale.y = rag_radius_m_ * 2.0;
        m.scale.z = 0.16;
        m.color.a = 0.85f;
        if (e.picked) {
          m.color.r = 0.5f; m.color.g = 0.5f; m.color.b = 0.5f;
        } else if (e.hits >= min_hits) {
          m.color.r = 0.1f; m.color.g = 0.9f; m.color.b = 0.2f;
        } else {
          m.color.r = 1.0f; m.color.g = 0.7f; m.color.b = 0.1f;
        }
        ma->markers.push_back(m);
      }
      pub_markers_->publish(std::move(*ma));
    }
  }

  std::string odom_frame_, base_frame_;
  double rag_radius_m_, floor_z_m_, max_floor_err_m_, max_range_m_;
  bool use_ray_fallback_, tf_latest_fallback_;

  tf2_ros::Buffer tf_buffer_;
  tf2_ros::TransformListener tf_listener_;
  std::mutex mtx_;
  StaticTargetMap map_;

  rclcpp::Publisher<robot_msgs::msg::TargetObjectArray>::SharedPtr pub_targets_;
  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr pub_markers_;
  rclcpp::Subscription<robot_msgs::msg::Detection2DArray>::SharedPtr sub_det_;
  rclcpp::Subscription<std_msgs::msg::UInt32>::SharedPtr sub_picked_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr srv_reset_;
  rclcpp::TimerBase::SharedPtr timer_;
};
}

RCLCPP_COMPONENTS_REGISTER_NODE(target_mapper::MapperComponent)
