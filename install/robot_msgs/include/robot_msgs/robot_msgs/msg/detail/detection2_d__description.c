// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_msgs:msg/Detection2D.idl
// generated code does not contain a copyright notice

#include "robot_msgs/msg/detail/detection2_d__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_msgs
const rosidl_type_hash_t *
robot_msgs__msg__Detection2D__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x09, 0x49, 0xdd, 0xd9, 0x2c, 0xe8, 0x76, 0xeb,
      0x79, 0x41, 0x24, 0x98, 0x11, 0xca, 0x97, 0x77,
      0x95, 0x0f, 0x38, 0x20, 0x36, 0xa2, 0xa2, 0x54,
      0x00, 0xb7, 0x98, 0x42, 0x90, 0xf0, 0x5c, 0x78,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_msgs__msg__Detection2D__TYPE_NAME[] = "robot_msgs/msg/Detection2D";

// Define type names, field names, and default values
static char robot_msgs__msg__Detection2D__FIELD_NAME__class_id[] = "class_id";
static char robot_msgs__msg__Detection2D__FIELD_NAME__conf[] = "conf";
static char robot_msgs__msg__Detection2D__FIELD_NAME__xn[] = "xn";
static char robot_msgs__msg__Detection2D__FIELD_NAME__yn[] = "yn";
static char robot_msgs__msg__Detection2D__FIELD_NAME__depth_m[] = "depth_m";
static char robot_msgs__msg__Detection2D__FIELD_NAME__yaw_img[] = "yaw_img";

static rosidl_runtime_c__type_description__Field robot_msgs__msg__Detection2D__FIELDS[] = {
  {
    {robot_msgs__msg__Detection2D__FIELD_NAME__class_id, 8, 8},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__Detection2D__FIELD_NAME__conf, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__Detection2D__FIELD_NAME__xn, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__Detection2D__FIELD_NAME__yn, 2, 2},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__Detection2D__FIELD_NAME__depth_m, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__Detection2D__FIELD_NAME__yaw_img, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
robot_msgs__msg__Detection2D__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_msgs__msg__Detection2D__TYPE_NAME, 26, 26},
      {robot_msgs__msg__Detection2D__FIELDS, 6, 6},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "int32 class_id\n"
  "float32 conf\n"
  "float32 xn\n"
  "float32 yn\n"
  "float32 depth_m\n"
  "float32 yaw_img";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_msgs__msg__Detection2D__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_msgs__msg__Detection2D__TYPE_NAME, 26, 26},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 82, 82},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_msgs__msg__Detection2D__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_msgs__msg__Detection2D__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
