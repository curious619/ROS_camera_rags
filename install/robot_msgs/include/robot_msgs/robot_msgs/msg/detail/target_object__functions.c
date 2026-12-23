// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from robot_msgs:msg/TargetObject.idl
// generated code does not contain a copyright notice
#include "robot_msgs/msg/detail/target_object__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `position`
#include "geometry_msgs/msg/detail/point__functions.h"

bool
robot_msgs__msg__TargetObject__init(robot_msgs__msg__TargetObject * msg)
{
  if (!msg) {
    return false;
  }
  // id
  // status
  // position
  if (!geometry_msgs__msg__Point__init(&msg->position)) {
    robot_msgs__msg__TargetObject__fini(msg);
    return false;
  }
  // yaw
  // hits
  return true;
}

void
robot_msgs__msg__TargetObject__fini(robot_msgs__msg__TargetObject * msg)
{
  if (!msg) {
    return;
  }
  // id
  // status
  // position
  geometry_msgs__msg__Point__fini(&msg->position);
  // yaw
  // hits
}

bool
robot_msgs__msg__TargetObject__are_equal(const robot_msgs__msg__TargetObject * lhs, const robot_msgs__msg__TargetObject * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // id
  if (lhs->id != rhs->id) {
    return false;
  }
  // status
  if (lhs->status != rhs->status) {
    return false;
  }
  // position
  if (!geometry_msgs__msg__Point__are_equal(
      &(lhs->position), &(rhs->position)))
  {
    return false;
  }
  // yaw
  if (lhs->yaw != rhs->yaw) {
    return false;
  }
  // hits
  if (lhs->hits != rhs->hits) {
    return false;
  }
  return true;
}

bool
robot_msgs__msg__TargetObject__copy(
  const robot_msgs__msg__TargetObject * input,
  robot_msgs__msg__TargetObject * output)
{
  if (!input || !output) {
    return false;
  }
  // id
  output->id = input->id;
  // status
  output->status = input->status;
  // position
  if (!geometry_msgs__msg__Point__copy(
      &(input->position), &(output->position)))
  {
    return false;
  }
  // yaw
  output->yaw = input->yaw;
  // hits
  output->hits = input->hits;
  return true;
}

robot_msgs__msg__TargetObject *
robot_msgs__msg__TargetObject__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__TargetObject * msg = (robot_msgs__msg__TargetObject *)allocator.allocate(sizeof(robot_msgs__msg__TargetObject), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(robot_msgs__msg__TargetObject));
  bool success = robot_msgs__msg__TargetObject__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
robot_msgs__msg__TargetObject__destroy(robot_msgs__msg__TargetObject * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    robot_msgs__msg__TargetObject__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
robot_msgs__msg__TargetObject__Sequence__init(robot_msgs__msg__TargetObject__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__TargetObject * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(robot_msgs__msg__TargetObject)) {
      return false;
    }
    data = (robot_msgs__msg__TargetObject *)allocator.zero_allocate(size, sizeof(robot_msgs__msg__TargetObject), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = robot_msgs__msg__TargetObject__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        robot_msgs__msg__TargetObject__fini(&data[i - 1]);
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
robot_msgs__msg__TargetObject__Sequence__fini(robot_msgs__msg__TargetObject__Sequence * array)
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
      robot_msgs__msg__TargetObject__fini(&array->data[i]);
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

robot_msgs__msg__TargetObject__Sequence *
robot_msgs__msg__TargetObject__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  robot_msgs__msg__TargetObject__Sequence * array = (robot_msgs__msg__TargetObject__Sequence *)allocator.allocate(sizeof(robot_msgs__msg__TargetObject__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = robot_msgs__msg__TargetObject__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
robot_msgs__msg__TargetObject__Sequence__destroy(robot_msgs__msg__TargetObject__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    robot_msgs__msg__TargetObject__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
robot_msgs__msg__TargetObject__Sequence__are_equal(const robot_msgs__msg__TargetObject__Sequence * lhs, const robot_msgs__msg__TargetObject__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!robot_msgs__msg__TargetObject__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
robot_msgs__msg__TargetObject__Sequence__copy(
  const robot_msgs__msg__TargetObject__Sequence * input,
  robot_msgs__msg__TargetObject__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(robot_msgs__msg__TargetObject)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(robot_msgs__msg__TargetObject);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    robot_msgs__msg__TargetObject * data =
      (robot_msgs__msg__TargetObject *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!robot_msgs__msg__TargetObject__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          robot_msgs__msg__TargetObject__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!robot_msgs__msg__TargetObject__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
