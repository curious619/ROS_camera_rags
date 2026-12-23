// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from robot_msgs:msg/Detection2D.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/detection2_d.hpp"


#ifndef ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__TRAITS_HPP_
#define ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "robot_msgs/msg/detail/detection2_d__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace robot_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const Detection2D & msg,
  std::ostream & out)
{
  out << "{";
  // member: class_id
  {
    out << "class_id: ";
    rosidl_generator_traits::value_to_yaml(msg.class_id, out);
    out << ", ";
  }

  // member: conf
  {
    out << "conf: ";
    rosidl_generator_traits::value_to_yaml(msg.conf, out);
    out << ", ";
  }

  // member: xn
  {
    out << "xn: ";
    rosidl_generator_traits::value_to_yaml(msg.xn, out);
    out << ", ";
  }

  // member: yn
  {
    out << "yn: ";
    rosidl_generator_traits::value_to_yaml(msg.yn, out);
    out << ", ";
  }

  // member: depth_m
  {
    out << "depth_m: ";
    rosidl_generator_traits::value_to_yaml(msg.depth_m, out);
    out << ", ";
  }

  // member: yaw_img
  {
    out << "yaw_img: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_img, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Detection2D & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: class_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "class_id: ";
    rosidl_generator_traits::value_to_yaml(msg.class_id, out);
    out << "\n";
  }

  // member: conf
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "conf: ";
    rosidl_generator_traits::value_to_yaml(msg.conf, out);
    out << "\n";
  }

  // member: xn
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "xn: ";
    rosidl_generator_traits::value_to_yaml(msg.xn, out);
    out << "\n";
  }

  // member: yn
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yn: ";
    rosidl_generator_traits::value_to_yaml(msg.yn, out);
    out << "\n";
  }

  // member: depth_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "depth_m: ";
    rosidl_generator_traits::value_to_yaml(msg.depth_m, out);
    out << "\n";
  }

  // member: yaw_img
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw_img: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_img, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Detection2D & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace robot_msgs

namespace rosidl_generator_traits
{

[[deprecated("use robot_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const robot_msgs::msg::Detection2D & msg,
  std::ostream & out, size_t indentation = 0)
{
  robot_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use robot_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const robot_msgs::msg::Detection2D & msg)
{
  return robot_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<robot_msgs::msg::Detection2D>()
{
  return "robot_msgs::msg::Detection2D";
}

template<>
inline const char * name<robot_msgs::msg::Detection2D>()
{
  return "robot_msgs/msg/Detection2D";
}

template<>
struct has_fixed_size<robot_msgs::msg::Detection2D>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<robot_msgs::msg::Detection2D>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<robot_msgs::msg::Detection2D>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__TRAITS_HPP_
