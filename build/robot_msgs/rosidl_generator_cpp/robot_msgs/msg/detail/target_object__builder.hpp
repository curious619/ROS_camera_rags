// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_msgs:msg/TargetObject.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/target_object.hpp"


#ifndef ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__BUILDER_HPP_
#define ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_msgs/msg/detail/target_object__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_msgs
{

namespace msg
{

namespace builder
{

class Init_TargetObject_hits
{
public:
  explicit Init_TargetObject_hits(::robot_msgs::msg::TargetObject & msg)
  : msg_(msg)
  {}
  ::robot_msgs::msg::TargetObject hits(::robot_msgs::msg::TargetObject::_hits_type arg)
  {
    msg_.hits = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_msgs::msg::TargetObject msg_;
};

class Init_TargetObject_yaw
{
public:
  explicit Init_TargetObject_yaw(::robot_msgs::msg::TargetObject & msg)
  : msg_(msg)
  {}
  Init_TargetObject_hits yaw(::robot_msgs::msg::TargetObject::_yaw_type arg)
  {
    msg_.yaw = std::move(arg);
    return Init_TargetObject_hits(msg_);
  }

private:
  ::robot_msgs::msg::TargetObject msg_;
};

class Init_TargetObject_position
{
public:
  explicit Init_TargetObject_position(::robot_msgs::msg::TargetObject & msg)
  : msg_(msg)
  {}
  Init_TargetObject_yaw position(::robot_msgs::msg::TargetObject::_position_type arg)
  {
    msg_.position = std::move(arg);
    return Init_TargetObject_yaw(msg_);
  }

private:
  ::robot_msgs::msg::TargetObject msg_;
};

class Init_TargetObject_status
{
public:
  explicit Init_TargetObject_status(::robot_msgs::msg::TargetObject & msg)
  : msg_(msg)
  {}
  Init_TargetObject_position status(::robot_msgs::msg::TargetObject::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_TargetObject_position(msg_);
  }

private:
  ::robot_msgs::msg::TargetObject msg_;
};

class Init_TargetObject_id
{
public:
  Init_TargetObject_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TargetObject_status id(::robot_msgs::msg::TargetObject::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_TargetObject_status(msg_);
  }

private:
  ::robot_msgs::msg::TargetObject msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_msgs::msg::TargetObject>()
{
  return robot_msgs::msg::builder::Init_TargetObject_id();
}

}  // namespace robot_msgs

#endif  // ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__BUILDER_HPP_
