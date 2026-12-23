// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_msgs:msg/ArmCommand.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/arm_command.h"


#ifndef ROBOT_MSGS__MSG__DETAIL__ARM_COMMAND__STRUCT_H_
#define ROBOT_MSGS__MSG__DETAIL__ARM_COMMAND__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Constant 'MODE_IDLE'.
enum
{
  robot_msgs__msg__ArmCommand__MODE_IDLE = 0
};

/// Constant 'MODE_PREPARE'.
enum
{
  robot_msgs__msg__ArmCommand__MODE_PREPARE = 1
};

/// Constant 'MODE_PICK'.
enum
{
  robot_msgs__msg__ArmCommand__MODE_PICK = 2
};

/// Constant 'MODE_HOME'.
enum
{
  robot_msgs__msg__ArmCommand__MODE_HOME = 3
};

/// Struct defined in msg/ArmCommand in the package robot_msgs.
typedef struct robot_msgs__msg__ArmCommand
{
  uint8_t mode;
  float x;
  float y;
  float z;
  float yaw;
} robot_msgs__msg__ArmCommand;

// Struct for a sequence of robot_msgs__msg__ArmCommand.
typedef struct robot_msgs__msg__ArmCommand__Sequence
{
  robot_msgs__msg__ArmCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_msgs__msg__ArmCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_MSGS__MSG__DETAIL__ARM_COMMAND__STRUCT_H_
