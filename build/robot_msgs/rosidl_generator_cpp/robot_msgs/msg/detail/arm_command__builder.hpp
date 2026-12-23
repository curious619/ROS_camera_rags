// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_msgs:msg/ArmCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/arm_command.hpp"


#ifndef ROBOT_MSGS__MSG__DETAIL__ARM_COMMAND__BUILDER_HPP_
#define ROBOT_MSGS__MSG__DETAIL__ARM_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_msgs/msg/detail/arm_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_msgs
{

namespace msg
{

namespace builder
{

class Init_ArmCommand_yaw
{
public:
  explicit Init_ArmCommand_yaw(::robot_msgs::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  ::robot_msgs::msg::ArmCommand yaw(::robot_msgs::msg::ArmCommand::_yaw_type arg)
  {
    msg_.yaw = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_msgs::msg::ArmCommand msg_;
};

class Init_ArmCommand_z
{
public:
  explicit Init_ArmCommand_z(::robot_msgs::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_yaw z(::robot_msgs::msg::ArmCommand::_z_type arg)
  {
    msg_.z = std::move(arg);
    return Init_ArmCommand_yaw(msg_);
  }

private:
  ::robot_msgs::msg::ArmCommand msg_;
};

class Init_ArmCommand_y
{
public:
  explicit Init_ArmCommand_y(::robot_msgs::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_z y(::robot_msgs::msg::ArmCommand::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_ArmCommand_z(msg_);
  }

private:
  ::robot_msgs::msg::ArmCommand msg_;
};

class Init_ArmCommand_x
{
public:
  explicit Init_ArmCommand_x(::robot_msgs::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_y x(::robot_msgs::msg::ArmCommand::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_ArmCommand_y(msg_);
  }

private:
  ::robot_msgs::msg::ArmCommand msg_;
};

class Init_ArmCommand_mode
{
public:
  Init_ArmCommand_mode()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmCommand_x mode(::robot_msgs::msg::ArmCommand::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_ArmCommand_x(msg_);
  }

private:
  ::robot_msgs::msg::ArmCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_msgs::msg::ArmCommand>()
{
  return robot_msgs::msg::builder::Init_ArmCommand_mode();
}

}  // namespace robot_msgs

#endif  // ROBOT_MSGS__MSG__DETAIL__ARM_COMMAND__BUILDER_HPP_
