// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_msgs:msg/TargetObjectArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/target_object_array.hpp"


#ifndef ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT_ARRAY__BUILDER_HPP_
#define ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT_ARRAY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_msgs/msg/detail/target_object_array__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_msgs
{

namespace msg
{

namespace builder
{

class Init_TargetObjectArray_targets
{
public:
  explicit Init_TargetObjectArray_targets(::robot_msgs::msg::TargetObjectArray & msg)
  : msg_(msg)
  {}
  ::robot_msgs::msg::TargetObjectArray targets(::robot_msgs::msg::TargetObjectArray::_targets_type arg)
  {
    msg_.targets = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_msgs::msg::TargetObjectArray msg_;
};

class Init_TargetObjectArray_header
{
public:
  Init_TargetObjectArray_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TargetObjectArray_targets header(::robot_msgs::msg::TargetObjectArray::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_TargetObjectArray_targets(msg_);
  }

private:
  ::robot_msgs::msg::TargetObjectArray msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_msgs::msg::TargetObjectArray>()
{
  return robot_msgs::msg::builder::Init_TargetObjectArray_header();
}

}  // namespace robot_msgs

#endif  // ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT_ARRAY__BUILDER_HPP_
