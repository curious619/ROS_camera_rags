#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

namespace target_mapper
{
struct TargetEntry
{
  uint32_t id{0};
  double x{0.0};
  double y{0.0};
  double z{0.0};
  double var_xy{1.0};
  double var_z{1.0};
  double cos2yaw{0.0};
  double sin2yaw{0.0};
  double yaw_w{0.0};
  uint32_t hits{0};
  bool picked{false};
  double last_seen_s{0.0};

  double yaw() const
  {
    return (yaw_w > 1e-6) ? 0.5 * std::atan2(sin2yaw, cos2yaw) : 0.0;
  }
};

class StaticTargetMap
{
public:
  struct Options
  {
    double match_radius_m{0.30};
    uint32_t min_hits{2};
    double forget_s{30.0};
    double sigma_xy0{0.02};
    double sigma_xy_per_m{0.04};
    double sigma_z0{0.02};
    double sigma_z_per_m{0.05};
    double min_var{1e-4};
    size_t max_entries{100};
  };

  StaticTargetMap() = default;
  explicit StaticTargetMap(const Options & opt)
  : opt_(opt) {}

  void set_options(const Options & opt) {opt_ = opt;}

  void reset()
  {
    entries_.clear();
    next_id_ = 1;
  }

  bool mark_picked(uint32_t id)
  {
    for (auto & e : entries_) {
      if (e.id == id) {
        e.picked = true;
        return true;
      }
    }
    return false;
  }

  void update(
    double mx, double my, double mz,
    double myaw, bool has_yaw,
    double depth_est, double now_s)
  {
    const double s_xy = opt_.sigma_xy0 + opt_.sigma_xy_per_m * std::max(0.2, depth_est);
    const double s_z = opt_.sigma_z0 + opt_.sigma_z_per_m * std::max(0.2, depth_est);
    const double m_var_xy = s_xy * s_xy;
    const double m_var_z = s_z * s_z;

    const double r2_max = opt_.match_radius_m * opt_.match_radius_m;
    int best_idx = -1;
    double best_d2 = r2_max;
    for (size_t i = 0; i < entries_.size(); ++i) {
      const double dx = mx - entries_[i].x;
      const double dy = my - entries_[i].y;
      const double d2 = dx * dx + dy * dy;
      if (d2 < best_d2) {
        best_d2 = d2;
        best_idx = static_cast<int>(i);
      }
    }

    if (best_idx >= 0) {
      TargetEntry & e = entries_[best_idx];
      e.last_seen_s = now_s;
      if (e.picked) {
        return;
      }
      const double k_xy = e.var_xy / (e.var_xy + m_var_xy);
      e.x += k_xy * (mx - e.x);
      e.y += k_xy * (my - e.y);
      e.var_xy = std::max(opt_.min_var, (1.0 - k_xy) * e.var_xy);

      const double k_z = e.var_z / (e.var_z + m_var_z);
      e.z += k_z * (mz - e.z);
      e.var_z = std::max(opt_.min_var, (1.0 - k_z) * e.var_z);

      if (has_yaw) {
        const double wy = 1.0 / std::max(0.005, m_var_xy);
        e.cos2yaw += wy * std::cos(2.0 * myaw);
        e.sin2yaw += wy * std::sin(2.0 * myaw);
        e.yaw_w += wy;
      }
      ++e.hits;
    } else {
      if (entries_.size() >= opt_.max_entries) {
        auto oldest = std::min_element(
          entries_.begin(), entries_.end(),
          [](const TargetEntry & a, const TargetEntry & b) {return a.last_seen_s < b.last_seen_s;});
        if (oldest != entries_.end()) {
          entries_.erase(oldest);
        }
      }
      TargetEntry e;
      e.id = next_id_++;
      e.x = mx;
      e.y = my;
      e.z = mz;
      e.var_xy = m_var_xy;
      e.var_z = m_var_z;
      if (has_yaw) {
        const double wy = 1.0 / std::max(0.005, m_var_xy);
        e.cos2yaw = wy * std::cos(2.0 * myaw);
        e.sin2yaw = wy * std::sin(2.0 * myaw);
        e.yaw_w = wy;
      }
      e.hits = 1;
      e.last_seen_s = now_s;
      entries_.push_back(e);
    }
  }

  void prune(double now_s)
  {
    if (opt_.forget_s <= 0.0) {
      return;
    }
    entries_.erase(
      std::remove_if(
        entries_.begin(), entries_.end(),
        [&](const TargetEntry & e) {return (now_s - e.last_seen_s) > opt_.forget_s;}),
      entries_.end());
  }

  const std::vector<TargetEntry> & entries() const {return entries_;}
  uint32_t min_hits() const {return opt_.min_hits;}

private:
  Options opt_;
  std::vector<TargetEntry> entries_;
  uint32_t next_id_{1};
};
}  // namespace target_mapper
