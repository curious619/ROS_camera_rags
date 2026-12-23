// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_msgs:msg/Detection2D.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/detection2_d.h"


#ifndef ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__STRUCT_H_
#define ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/Detection2D in the package robot_msgs.
typedef struct robot_msgs__msg__Detection2D
{
  int32_t class_id;
  float conf;
  float xn;
  float yn;
  float depth_m;
  float yaw_img;
} robot_msgs__msg__Detection2D;

// Struct for a sequence of robot_msgs__msg__Detection2D.
typedef struct robot_msgs__msg__Detection2D__Sequence
{
  robot_msgs__msg__Detection2D * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_msgs__msg__Detection2D__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_MSGS__MSG__DETAIL__DETECTION2_D__STRUCT_H_
