// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_msgs:msg/Detection2DArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/detection2_d_array.h"


#ifndef ROBOT_MSGS__MSG__DETAIL__DETECTION2_D_ARRAY__STRUCT_H_
#define ROBOT_MSGS__MSG__DETAIL__DETECTION2_D_ARRAY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'detections'
#include "robot_msgs/msg/detail/detection2_d__struct.h"

/// Struct defined in msg/Detection2DArray in the package robot_msgs.
typedef struct robot_msgs__msg__Detection2DArray
{
  std_msgs__msg__Header header;
  robot_msgs__msg__Detection2D__Sequence detections;
  float infer_ms;
} robot_msgs__msg__Detection2DArray;

// Struct for a sequence of robot_msgs__msg__Detection2DArray.
typedef struct robot_msgs__msg__Detection2DArray__Sequence
{
  robot_msgs__msg__Detection2DArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_msgs__msg__Detection2DArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_MSGS__MSG__DETAIL__DETECTION2_D_ARRAY__STRUCT_H_
