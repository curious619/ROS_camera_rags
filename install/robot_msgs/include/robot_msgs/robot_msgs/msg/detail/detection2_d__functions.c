// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from robot_msgs:msg/Detection2D.idl
// generated code does not contain a copyright notice
#include "robot_msgs/msg/detail/detection2_d__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
robot_msgs__msg__Detection2D__init(robot_msgs__msg__Detection2D * msg)
{
  if (!msg) {
    return false;
  }
  // class_id
  // conf
  // xn
  // yn
  // depth_m
  // yaw_img
  return true;
}

void
robot_msgs__msg__Detection2D__fini(robot_msgs__msg__Detection2D * msg)
{
  if (!msg) {
    return;
  }
  // class_id
  // conf
  // xn
  // yn
  // depth_m
  // yaw_img
}

bool
robot_msgs__msg__Detection2D__are_equal(const robot_msgs__msg__Detection2D * lhs, const robot_msgs__msg__Detection2D * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // class_id
  if (lhs->class_id != rhs->class_id) {
    return false;
  }
  // conf
  if (lhs->conf != rhs->conf) {
    return false;
  }
  // xn
  if (lhs->xn != rhs->xn) {
    return false;
  }
  // yn
  if (lhs->yn != rhs->yn) {
    return false;
  }
  // depth_m
  if (lhs->depth_m != rhs->depth_m) {
    return false;
  }
  // yaw_img
  if (lhs->yaw_img != rhs->yaw_img) {
    return false;
  }
  return true;
}

bool
robot_msgs__msg__Detection2D__copy(
  const robot_msgs__msg__Detection2D * input,
  robot_msgs__msg__Detection2D * output)
{
  if (!input || !output) {
    return false;
  }
  // class_id
  output->class_id = input->class_id;
  // conf
  output->conf = input->conf;
  // xn
  output->xn = input->xn;
  // yn
  output->yn = input->yn;
  // depth_m
  output->depth_m = input->depth_m;
  // yaw_img
  output->yaw_img = input->yaw_img;
  return true;
}

robot_msgs__msg__Detection2D *
robot_msgs__msg__Detection2D__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__Detection2D * msg = (robot_msgs__msg__Detection2D *)allocator.allocate(sizeof(robot_msgs__msg__Detection2D), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(robot_msgs__msg__Detection2D));
  bool success = robot_msgs__msg__Detection2D__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
robot_msgs__msg__Detection2D__destroy(robot_msgs__msg__Detection2D * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    robot_msgs__msg__Detection2D__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
robot_msgs__msg__Detection2D__Sequence__init(robot_msgs__msg__Detection2D__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__Detection2D * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(robot_msgs__msg__Detection2D)) {
      return false;
    }
    data = (robot_msgs__msg__Detection2D *)allocator.zero_allocate(size, sizeof(robot_msgs__msg__Detection2D), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = robot_msgs__msg__Detection2D__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        robot_msgs__msg__Detection2D__fini(&data[i - 1]);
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
robot_msgs__msg__Detection2D__Sequence__fini(robot_msgs__msg__Detection2D__Sequence * array)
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
      robot_msgs__msg__Detection2D__fini(&array->data[i]);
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

robot_msgs__msg__Detection2D__Sequence *
robot_msgs__msg__Detection2D__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__Detection2D__Sequence * array = (robot_msgs__msg__Detection2D__Sequence *)allocator.allocate(sizeof(robot_msgs__msg__Detection2D__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = robot_msgs__msg__Detection2D__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
robot_msgs__msg__Detection2D__Sequence__destroy(robot_msgs__msg__Detection2D__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    robot_msgs__msg__Detection2D__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
robot_msgs__msg__Detection2D__Sequence__are_equal(const robot_msgs__msg__Detection2D__Sequence * lhs, const robot_msgs__msg__Detection2D__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!robot_msgs__msg__Detection2D__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
robot_msgs__msg__Detection2D__Sequence__copy(
  const robot_msgs__msg__Detection2D__Sequence * input,
  robot_msgs__msg__Detection2D__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(robot_msgs__msg__Detection2D)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(robot_msgs__msg__Detection2D);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    robot_msgs__msg__Detection2D * data =
      (robot_msgs__msg__Detection2D *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!robot_msgs__msg__Detection2D__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          robot_msgs__msg__Detection2D__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!robot_msgs__msg__Detection2D__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
