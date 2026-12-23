// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from robot_msgs:msg/ArmCommand.idl
// generated code does not contain a copyright notice
#include "robot_msgs/msg/detail/arm_command__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
robot_msgs__msg__ArmCommand__init(robot_msgs__msg__ArmCommand * msg)
{
  if (!msg) {
    return false;
  }
  // mode
  // x
  // y
  // z
  // yaw
  return true;
}

void
robot_msgs__msg__ArmCommand__fini(robot_msgs__msg__ArmCommand * msg)
{
  if (!msg) {
    return;
  }
  // mode
  // x
  // y
  // z
  // yaw
}

bool
robot_msgs__msg__ArmCommand__are_equal(const robot_msgs__msg__ArmCommand * lhs, const robot_msgs__msg__ArmCommand * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  // x
  if (lhs->x != rhs->x) {
    return false;
  }
  // y
  if (lhs->y != rhs->y) {
    return false;
  }
  // z
  if (lhs->z != rhs->z) {
    return false;
  }
  // yaw
  if (lhs->yaw != rhs->yaw) {
    return false;
  }
  return true;
}

bool
robot_msgs__msg__ArmCommand__copy(
  const robot_msgs__msg__ArmCommand * input,
  robot_msgs__msg__ArmCommand * output)
{
  if (!input || !output) {
    return false;
  }
  // mode
  output->mode = input->mode;
  // x
  output->x = input->x;
  // y
  output->y = input->y;
  // z
  output->z = input->z;
  // yaw
  output->yaw = input->yaw;
  return true;
}

robot_msgs__msg__ArmCommand *
robot_msgs__msg__ArmCommand__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__ArmCommand * msg = (robot_msgs__msg__ArmCommand *)allocator.allocate(sizeof(robot_msgs__msg__ArmCommand), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(robot_msgs__msg__ArmCommand));
  bool success = robot_msgs__msg__ArmCommand__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
robot_msgs__msg__ArmCommand__destroy(robot_msgs__msg__ArmCommand * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    robot_msgs__msg__ArmCommand__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
robot_msgs__msg__ArmCommand__Sequence__init(robot_msgs__msg__ArmCommand__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__ArmCommand * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(robot_msgs__msg__ArmCommand)) {
      return false;
    }
    data = (robot_msgs__msg__ArmCommand *)allocator.zero_allocate(size, sizeof(robot_msgs__msg__ArmCommand), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = robot_msgs__msg__ArmCommand__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        robot_msgs__msg__ArmCommand__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
robot_msgs__msg__ArmCommand__Sequence__fini(robot_msgs__msg__ArmCommand__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      robot_msgs__msg__ArmCommand__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

robot_msgs__msg__ArmCommand__Sequence *
robot_msgs__msg__ArmCommand__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__ArmCommand__Sequence * array = (robot_msgs__msg__ArmCommand__Sequence *)allocator.allocate(sizeof(robot_msgs__msg__ArmCommand__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = robot_msgs__msg__ArmCommand__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
robot_msgs__msg__ArmCommand__Sequence__destroy(robot_msgs__msg__ArmCommand__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    robot_msgs__msg__ArmCommand__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
robot_msgs__msg__ArmCommand__Sequence__are_equal(const robot_msgs__msg__ArmCommand__Sequence * lhs, const robot_msgs__msg__ArmCommand__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!robot_msgs__msg__ArmCommand__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
robot_msgs__msg__ArmCommand__Sequence__copy(
  const robot_msgs__msg__ArmCommand__Sequence * input,
  robot_msgs__msg__ArmCommand__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(robot_msgs__msg__ArmCommand)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(robot_msgs__msg__ArmCommand);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    robot_msgs__msg__ArmCommand * data =
      (robot_msgs__msg__ArmCommand *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!robot_msgs__msg__ArmCommand__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          robot_msgs__msg__ArmCommand__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!robot_msgs__msg__ArmCommand__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
