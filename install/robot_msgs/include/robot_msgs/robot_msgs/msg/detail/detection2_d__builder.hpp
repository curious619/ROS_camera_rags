// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_msgs:msg/Detection2D.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/detection2_d.hpp"


#ifndef ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__BUILDER_HPP_
#define ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_msgs/msg/detail/detection2_d__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_msgs
{

namespace msg
{

namespace builder
{

class Init_Detection2D_yaw_img
{
public:
  explicit Init_Detection2D_yaw_img(::robot_msgs::msg::Detection2D & msg)
  : msg_(msg)
  {}
  ::robot_msgs::msg::Detection2D yaw_img(::robot_msgs::msg::Detection2D::_yaw_img_type arg)
  {
    msg_.yaw_img = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_msgs::msg::Detection2D msg_;
};

class Init_Detection2D_depth_m
{
public:
  explicit Init_Detection2D_depth_m(::robot_msgs::msg::Detection2D & msg)
  : msg_(msg)
  {}
  Init_Detection2D_yaw_img depth_m(::robot_msgs::msg::Detection2D::_depth_m_type arg)
  {
    msg_.depth_m = std::move(arg);
    return Init_Detection2D_yaw_img(msg_);
  }

private:
  ::robot_msgs::msg::Detection2D msg_;
};

class Init_Detection2D_yn
{
public:
  explicit Init_Detection2D_yn(::robot_msgs::msg::Detection2D & msg)
  : msg_(msg)
  {}
  Init_Detection2D_depth_m yn(::robot_msgs::msg::Detection2D::_yn_type arg)
  {
    msg_.yn = std::move(arg);
    return Init_Detection2D_depth_m(msg_);
  }

private:
  ::robot_msgs::msg::Detection2D msg_;
};

class Init_Detection2D_xn
{
public:
  explicit Init_Detection2D_xn(::robot_msgs::msg::Detection2D & msg)
  : msg_(msg)
  {}
  Init_Detection2D_yn xn(::robot_msgs::msg::Detection2D::_xn_type arg)
  {
    msg_.xn = std::move(arg);
    return Init_Detection2D_yn(msg_);
  }

private:
  ::robot_msgs::msg::Detection2D msg_;
};

class Init_Detection2D_conf
{
public:
  explicit Init_Detection2D_conf(::robot_msgs::msg::Detection2D & msg)
  : msg_(msg)
  {}
  Init_Detection2D_xn conf(::robot_msgs::msg::Detection2D::_conf_type arg)
  {
    msg_.conf = std::move(arg);
    return Init_Detection2D_xn(msg_);
  }

private:
  ::robot_msgs::msg::Detection2D msg_;
};

class Init_Detection2D_class_id
{
public:
  Init_Detection2D_class_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Detection2D_conf class_id(::robot_msgs::msg::Detection2D::_class_id_type arg)
  {
    msg_.class_id = std::move(arg);
    return Init_Detection2D_conf(msg_);
  }

private:
  ::robot_msgs::msg::Detection2D msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_msgs::msg::Detection2D>()
{
  return robot_msgs::msg::builder::Init_Detection2D_class_id();
}

}  // namespace robot_msgs

#endif  // ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__BUILDER_HPP_
