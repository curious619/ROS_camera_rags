// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_msgs:msg/TargetObjectArray.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/target_object_array.h"


#ifndef ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT_ARRAY__STRUCT_H_
#define ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT_ARRAY__STRUCT_H_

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
// Member 'targets'
#include "robot_msgs/msg/detail/target_object__struct.h"

/// Struct defined in msg/TargetObjectArray in the package robot_msgs.
typedef struct robot_msgs__msg__TargetObjectArray
{
  std_msgs__msg__Header header;
  robot_msgs__msg__TargetObject__Sequence targets;
} robot_msgs__msg__TargetObjectArray;

// Struct for a sequence of robot_msgs__msg__TargetObjectArray.
typedef struct robot_msgs__msg__TargetObjectArray__Sequence
{
  robot_msgs__msg__TargetObjectArray * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_msgs__msg__TargetObjectArray__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT_ARRAY__STRUCT_H_
