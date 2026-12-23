// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from robot_msgs:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#include "robot_msgs/msg/detail/arm_command__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_robot_msgs
const rosidl_type_hash_t *
robot_msgs__msg__ArmCommand__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xf4, 0x31, 0xbb, 0x04, 0x82, 0x15, 0xcc, 0x88,
      0x92, 0x67, 0x27, 0x0c, 0x5f, 0x49, 0xf7, 0xc4,
      0x80, 0x3b, 0x7c, 0x96, 0x89, 0xb3, 0x61, 0x82,
      0x36, 0xe4, 0x2d, 0x44, 0xbb, 0x75, 0xe0, 0x3d,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char robot_msgs__msg__ArmCommand__TYPE_NAME[] = "robot_msgs/msg/ArmCommand";

// Define type names, field names, and default values
static char robot_msgs__msg__ArmCommand__FIELD_NAME__mode[] = "mode";
static char robot_msgs__msg__ArmCommand__FIELD_NAME__x[] = "x";
static char robot_msgs__msg__ArmCommand__FIELD_NAME__y[] = "y";
static char robot_msgs__msg__ArmCommand__FIELD_NAME__z[] = "z";
static char robot_msgs__msg__ArmCommand__FIELD_NAME__yaw[] = "yaw";

static rosidl_runtime_c__type_description__Field robot_msgs__msg__ArmCommand__FIELDS[] = {
  {
    {robot_msgs__msg__ArmCommand__FIELD_NAME__mode, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT8,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__ArmCommand__FIELD_NAME__x, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__ArmCommand__FIELD_NAME__y, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__ArmCommand__FIELD_NAME__z, 1, 1},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {robot_msgs__msg__ArmCommand__FIELD_NAME__yaw, 3, 3},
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
robot_msgs__msg__ArmCommand__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {robot_msgs__msg__ArmCommand__TYPE_NAME, 25, 25},
      {robot_msgs__msg__ArmCommand__FIELDS, 5, 5},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "uint8 MODE_IDLE=0\n"
  "uint8 MODE_PREPARE=1\n"
  "uint8 MODE_PICK=2\n"
  "uint8 MODE_HOME=3\n"
  "\n"
  "uint8 mode\n"
  "float32 x\n"
  "float32 y\n"
  "float32 z\n"
  "float32 yaw";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
robot_msgs__msg__ArmCommand__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {robot_msgs__msg__ArmCommand__TYPE_NAME, 25, 25},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 129, 129},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
robot_msgs__msg__ArmCommand__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *robot_msgs__msg__ArmCommand__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
