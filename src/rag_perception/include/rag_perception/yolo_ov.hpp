#pragma once
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/dnn.hpp>
#include <opencv2/opencv.hpp>
#include <openvino/openvino.hpp>

namespace rag_perception
{
struct YoloDet
{
  int class_id{0};
  float conf{0.0f};
  cv::Rect2f box;
  cv::Rect mask_roi;
  cv::Mat mask;
};

class YoloOpenVINO
{
public:
  YoloOpenVINO(const std::string & model_path, const std::string & device, int fallback_imgsz = 640)
  {
    std::string xml_path = model_path;
    namespace fs = std::filesystem;
    if (fs::is_directory(model_path)) {
      xml_path.clear();
      for (const auto & e : fs::directory_iterator(model_path)) {
        if (e.path().extension() == ".xml") {
          xml_path = e.path().string();
          break;
        }
      }
      if (xml_path.empty()) {
        throw std::runtime_error("No .xml file found in OpenVINO model dir: " + model_path);
      }
    }

    core_.set_property(ov::cache_dir("/tmp/ov_cache"));
    auto model = core_.read_model(xml_path);
    const auto pshape = model->input().get_partial_shape();
    if (pshape.is_dynamic()) {
      net_h_ = fallback_imgsz;
      net_w_ = fallback_imgsz;
      model->reshape({{1, 3, net_h_, net_w_}});
    } else {
      const auto shape = model->input().get_shape();
      net_h_ = static_cast<int>(shape[2]);
      net_w_ = static_cast<int>(shape[3]);
    }
    compiled_ = core_.compile_model(
      model, device.empty() ? "CPU" : device,
      ov::hint::performance_mode(ov::hint::PerformanceMode::LATENCY));
    req_ = compiled_.create_infer_request();
    has_seg_ = (compiled_.outputs().size() >= 2);
    letterbox_rgb_ = cv::Mat(net_h_, net_w_, CV_8UC3);
    letterbox_gray_ = cv::Mat(net_h_, net_w_, CV_8UC1);
  }

  bool has_seg() const {return has_seg_;}
  int net_w() const {return net_w_;}
  int net_h() const {return net_h_;}

  std::vector<YoloDet> infer(
    const cv::Mat & img, bool is_rgb, float conf_th, float iou_th,
    const std::vector<int> & target_classes)
  {
    const float scale = std::min(
      static_cast<float>(net_w_) / img.cols,
      static_cast<float>(net_h_) / img.rows);
    const int new_w = static_cast<int>(std::round(img.cols * scale));
    const int new_h = static_cast<int>(std::round(img.rows * scale));
    const int pad_xi = (net_w_ - new_w) / 2;
    const int pad_yi = (net_h_ - new_h) / 2;

    ov::Tensor in_tensor = req_.get_input_tensor();
    float * dst = in_tensor.data<float>();
    const int plane = net_w_ * net_h_;
    float * r_ptr = dst;
    float * g_ptr = dst + plane;
    float * b_ptr = dst + 2 * plane;
    constexpr float kInv255 = 1.0f / 255.0f;

    if (img.channels() == 1) {
      letterbox_gray_.setTo(cv::Scalar(114));
      cv::Mat roi = letterbox_gray_(cv::Rect(pad_xi, pad_yi, new_w, new_h));
      cv::resize(img, roi, cv::Size(new_w, new_h), 0, 0, cv::INTER_LINEAR);
      const uint8_t * src = letterbox_gray_.ptr<uint8_t>();
      for (int i = 0; i < plane; ++i) {
        const float v = src[i] * kInv255;
        r_ptr[i] = v;
        g_ptr[i] = v;
        b_ptr[i] = v;
      }
    } else {
      letterbox_rgb_.setTo(cv::Scalar(114, 114, 114));
      cv::Mat roi = letterbox_rgb_(cv::Rect(pad_xi, pad_yi, new_w, new_h));
      cv::resize(img, roi, cv::Size(new_w, new_h), 0, 0, cv::INTER_LINEAR);
      if (!is_rgb) {
        cv::cvtColor(roi, roi, cv::COLOR_BGR2RGB);
      }
      const uint8_t * src = letterbox_rgb_.ptr<uint8_t>();
      for (int i = 0; i < plane; ++i) {
        r_ptr[i] = src[i * 3] * kInv255;
        g_ptr[i] = src[i * 3 + 1] * kInv255;
        b_ptr[i] = src[i * 3 + 2] * kInv255;
      }
    }

    req_.infer();

    const ov::Tensor out0_t = req_.get_output_tensor(0);
    const auto s0 = out0_t.get_shape();
    const int C = static_cast<int>(s0[1]);
    const int N = static_cast<int>(s0[2]);
    const float * out0 = out0_t.data<const float>();

    int nm = 0, mh = 0, mw = 0;
    const float * out1 = nullptr;
    if (has_seg_) {
      const ov::Tensor out1_t = req_.get_output_tensor(1);
      const auto s1 = out1_t.get_shape();
      nm = static_cast<int>(s1[1]);
      mh = static_cast<int>(s1[2]);
      mw = static_cast<int>(s1[3]);
      out1 = out1_t.data<const float>();
    }
    const int nc = C - 4 - nm;
    const bool all_cls = target_classes.empty();

    std::vector<cv::Rect2d> boxes;
    std::vector<float> scores;
    std::vector<int> cls_ids;
    std::vector<int> anchors;

    for (int a = 0; a < N; ++a) {
      int best_c = -1;
      float best_s = conf_th;
      for (int c = 0; c < nc; ++c) {
        const float sc = out0[(4 + c) * N + a];
        if (sc > best_s) {
          best_s = sc;
          best_c = c;
        }
      }
      if (best_c < 0) {
        continue;
      }
      if (!all_cls && std::find(target_classes.begin(), target_classes.end(), best_c) == target_classes.end()) {
        continue;
      }
      const float cx = out0[0 * N + a];
      const float cy = out0[1 * N + a];
      const float bw = out0[2 * N + a];
      const float bh = out0[3 * N + a];
      const float x1 = std::clamp((cx - 0.5f * bw - pad_xi) / scale, 0.0f, static_cast<float>(img.cols));
      const float y1 = std::clamp((cy - 0.5f * bh - pad_yi) / scale, 0.0f, static_cast<float>(img.rows));
      const float x2 = std::clamp((cx + 0.5f * bw - pad_xi) / scale, 0.0f, static_cast<float>(img.cols));
      const float y2 = std::clamp((cy + 0.5f * bh - pad_yi) / scale, 0.0f, static_cast<float>(img.rows));
      if (x2 - x1 < 2.0f || y2 - y1 < 2.0f) {
        continue;
      }
      boxes.emplace_back(x1, y1, x2 - x1, y2 - y1);
      scores.push_back(best_s);
      cls_ids.push_back(best_c);
      anchors.push_back(a);
    }

    std::vector<int> keep;
    cv::dnn::NMSBoxes(boxes, scores, conf_th, iou_th, keep);

    std::vector<YoloDet> dets;
    dets.reserve(keep.size());
    const float sx = static_cast<float>(mw) / net_w_;
    const float sy = static_cast<float>(mh) / net_h_;

    for (int idx : keep) {
      YoloDet d;
      d.class_id = cls_ids[idx];
      d.conf = scores[idx];
      d.box = cv::Rect2f(
        static_cast<float>(boxes[idx].x), static_cast<float>(boxes[idx].y),
        static_cast<float>(boxes[idx].width), static_cast<float>(boxes[idx].height));

      if (has_seg_ && out1 != nullptr) {
        const int a = anchors[idx];
        const int ix1 = std::clamp(static_cast<int>(std::floor(d.box.x)), 0, img.cols - 1);
        const int iy1 = std::clamp(static_cast<int>(std::floor(d.box.y)), 0, img.rows - 1);
        const int ix2 = std::clamp(static_cast<int>(std::ceil(d.box.x + d.box.width)), 0, img.cols);
        const int iy2 = std::clamp(static_cast<int>(std::ceil(d.box.y + d.box.height)), 0, img.rows);
        const cv::Rect img_roi(ix1, iy1, ix2 - ix1, iy2 - iy1);

        const int px1 = std::clamp(static_cast<int>(std::floor((d.box.x * scale + pad_xi) * sx)), 0, mw - 1);
        const int py1 = std::clamp(static_cast<int>(std::floor((d.box.y * scale + pad_yi) * sy)), 0, mh - 1);
        const int px2 = std::clamp(static_cast<int>(std::ceil(((d.box.x + d.box.width) * scale + pad_xi) * sx)), px1 + 1, mw);
        const int py2 = std::clamp(static_cast<int>(std::ceil(((d.box.y + d.box.height) * scale + pad_yi) * sy)), py1 + 1, mh);

        cv::Mat proto_roi(py2 - py1, px2 - px1, CV_32FC1);
        for (int py = py1; py < py2; ++py) {
          float * dst_row = proto_roi.ptr<float>(py - py1);
          for (int px = px1; px < px2; ++px) {
            float sum = 0.0f;
            const int pix = py * mw + px;
            for (int m = 0; m < nm; ++m) {
              sum += out0[(4 + nc + m) * N + a] * out1[m * mh * mw + pix];
            }
            dst_row[px - px1] = sum;
          }
        }
        cv::Mat resized;
        cv::resize(proto_roi, resized, img_roi.size(), 0, 0, cv::INTER_LINEAR);
        cv::Mat bin(img_roi.size(), CV_8UC1);
        for (int r = 0; r < resized.rows; ++r) {
          const float * sp = resized.ptr<float>(r);
          uint8_t * bp = bin.ptr<uint8_t>(r);
          for (int c = 0; c < resized.cols; ++c) {
            bp[c] = (sp[c] > 0.0f) ? 255 : 0;
          }
        }
        d.mask_roi = img_roi;
        d.mask = std::move(bin);
      }
      dets.push_back(std::move(d));
    }
    return dets;
  }

private:
  ov::Core core_;
  ov::CompiledModel compiled_;
  ov::InferRequest req_;
  cv::Mat letterbox_rgb_;
  cv::Mat letterbox_gray_;
  int net_w_{640};
  int net_h_{640};
  bool has_seg_{false};
};
}  // namespace rag_perception
