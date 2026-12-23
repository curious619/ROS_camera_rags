#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
#include <opencv2/opencv.hpp>

namespace rag_perception
{
struct ExtractResult
{
  float depth_m{std::numeric_limits<float>::quiet_NaN()};
  float px{0.0f};
  float py{0.0f};
  float yaw_img{0.0f};
  bool valid_geom{false};
};

inline float near_cluster_median(std::vector<float> & vals, float near_band, int min_px)
{
  if (static_cast<int>(vals.size()) < min_px) {
    return std::numeric_limits<float>::quiet_NaN();
  }
  std::sort(vals.begin(), vals.end());
  const size_t idx15 = static_cast<size_t>(0.15 * static_cast<double>(vals.size() - 1));
  const float z_lim = vals[idx15] + near_band;
  auto it_end = std::upper_bound(vals.begin(), vals.end(), z_lim);
  const size_t cnt = static_cast<size_t>(std::distance(vals.begin(), it_end));
  if (static_cast<int>(cnt) >= std::max(5, min_px / 2)) {
    return vals[cnt / 2];
  }
  return vals[vals.size() / 2];
}

inline ExtractResult extract_from_mask_roi(
  const cv::Mat & depth_m, const cv::Mat & roi_mask, const cv::Rect & roi,
  float min_d, float max_d, float near_band, int min_px)
{
  ExtractResult res;
  if (roi_mask.empty() || roi.width <= 0 || roi.height <= 0) {
    return res;
  }
  const cv::Moments m = cv::moments(roi_mask, true);
  if (m.m00 < 1.0) {
    return res;
  }
  res.valid_geom = true;
  res.px = static_cast<float>(roi.x + m.m10 / m.m00);
  res.py = static_cast<float>(roi.y + m.m01 / m.m00);
  const double denom = std::abs(m.mu20 - m.mu02) + std::abs(m.mu11);
  if (denom > 1e-6) {
    res.yaw_img = 0.5f * static_cast<float>(std::atan2(2.0 * m.mu11, m.mu20 - m.mu02));
  }

  cv::Mat eroded;
  cv::erode(roi_mask, eroded, cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3)));
  const cv::Mat depth_roi = depth_m(roi);
  std::vector<float> vals;
  vals.reserve(static_cast<size_t>(roi.width * roi.height));

  const cv::Mat * regions[2] = {&eroded, &roi_mask};
  for (const cv::Mat * region : regions) {
    vals.clear();
    for (int r = 0; r < region->rows; ++r) {
      const uint8_t * mp = region->ptr<uint8_t>(r);
      const float * dp = depth_roi.ptr<float>(r);
      for (int c = 0; c < region->cols; ++c) {
        if (mp[c] > 0) {
          const float d = dp[c];
          if (std::isfinite(d) && d > min_d && d < max_d) {
            vals.push_back(d);
          }
        }
      }
    }
    const float z = near_cluster_median(vals, near_band, min_px);
    if (std::isfinite(z)) {
      res.depth_m = z;
      break;
    }
  }
  return res;
}

inline ExtractResult extract_from_box(
  const cv::Mat & depth_m, const cv::Rect2f & box,
  float min_d, float max_d, float shrink, float near_band, int min_px)
{
  ExtractResult res;
  res.valid_geom = true;
  res.px = box.x + box.width * 0.5f;
  res.py = box.y + box.height * 0.5f;

  const int hw = std::max(2, static_cast<int>(box.width * shrink * 0.5f));
  const int hh = std::max(2, static_cast<int>(box.height * shrink * 0.5f));
  const int cx = static_cast<int>(res.px);
  const int cy = static_cast<int>(res.py);
  const cv::Rect img_rect(0, 0, depth_m.cols, depth_m.rows);
  const cv::Rect roi = cv::Rect(cx - hw, cy - hh, hw * 2, hh * 2) & img_rect;
  if (roi.width <= 0 || roi.height <= 0) {
    return res;
  }

  const cv::Mat depth_roi = depth_m(roi);
  std::vector<float> vals;
  vals.reserve(static_cast<size_t>(roi.width * roi.height));
  for (int r = 0; r < depth_roi.rows; ++r) {
    const float * dp = depth_roi.ptr<float>(r);
    for (int c = 0; c < depth_roi.cols; ++c) {
      const float d = dp[c];
      if (std::isfinite(d) && d > min_d && d < max_d) {
        vals.push_back(d);
      }
    }
  }
  res.depth_m = near_cluster_median(vals, near_band, min_px);
  return res;
}
}  // namespace rag_perception
