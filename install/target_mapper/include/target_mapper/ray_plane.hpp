#pragma once
#include <Eigen/Dense>

namespace target_mapper
{
inline bool intersect_ray_with_z_plane(
  const Eigen::Isometry3d & T_odom_cam,
  double xn, double yn,
  double plane_z, double max_range,
  Eigen::Vector3d & p_hit_odom)
{
  const Eigen::Vector3d origin = T_odom_cam.translation();
  const Eigen::Vector3d d_cam(xn, yn, 1.0);
  const Eigen::Vector3d d_odom = (T_odom_cam.linear() * d_cam).normalized();

  if (d_odom.z() > -0.05) {
    return false;
  }
  const double t = (plane_z - origin.z()) / d_odom.z();
  if (t <= 0.1 || t > max_range) {
    return false;
  }
  p_hit_odom = origin + t * d_odom;
  return true;
}
}  // namespace target_mapper
