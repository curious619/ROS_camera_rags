// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_msgs:msg/TargetObject.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/target_object.h"


#ifndef ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__STRUCT_H_
#define ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Constant 'STATUS_TENTATIVE'.
enum
{
  robot_msgs__msg__TargetObject__STATUS_TENTATIVE = 0
};

/// Constant 'STATUS_CONFIRMED'.
enum
{
  robot_msgs__msg__TargetObject__STATUS_CONFIRMED = 1
};

/// Constant 'STATUS_PICKED'.
enum
{
  robot_msgs__msg__TargetObject__STATUS_PICKED = 2
};

// Include directives for member types
// Member 'position'
#include "geometry_msgs/msg/detail/point__struct.h"

/// Struct defined in msg/TargetObject in the package robot_msgs.
typedef struct robot_msgs__msg__TargetObject
{
  uint32_t id;
  uint8_t status;
  geometry_msgs__msg__Point position;
  float yaw;
  uint32_t hits;
} robot_msgs__msg__TargetObject;

// Struct for a sequence of robot_msgs__msg__TargetObject.
typedef struct robot_msgs__msg__TargetObject__Sequence
{
  robot_msgs__msg__TargetObject * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_msgs__msg__TargetObject__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__STRUCT_H_
