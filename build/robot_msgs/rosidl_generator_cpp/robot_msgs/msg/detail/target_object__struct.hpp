// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from robot_msgs:msg/TargetObject.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "robot_msgs/msg/target_object.hpp"


#ifndef ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__STRUCT_HPP_
#define ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'position'
#include "geometry_msgs/msg/detail/point__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__robot_msgs__msg__TargetObject __attribute__((deprecated))
#else
# define DEPRECATED__robot_msgs__msg__TargetObject __declspec(deprecated)
#endif

namespace robot_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TargetObject_
{
  using Type = TargetObject_<ContainerAllocator>;

  explicit TargetObject_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : position(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = 0ul;
      this->status = 0;
      this->yaw = 0.0f;
      this->hits = 0ul;
    }
  }

  explicit TargetObject_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : position(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = 0ul;
      this->status = 0;
      this->yaw = 0.0f;
      this->hits = 0ul;
    }
  }

  // field types and members
  using _id_type =
    uint32_t;
  _id_type id;
  using _status_type =
    uint8_t;
  _status_type status;
  using _position_type =
    geometry_msgs::msg::Point_<ContainerAllocator>;
  _position_type position;
  using _yaw_type =
    float;
  _yaw_type yaw;
  using _hits_type =
    uint32_t;
  _hits_type hits;

  // setters for named parameter idiom
  Type & set__id(
    const uint32_t & _arg)
  {
    this->id = _arg;
    return *this;
  }
  Type & set__status(
    const uint8_t & _arg)
  {
    this->status = _arg;
    return *this;
  }
  Type & set__position(
    const geometry_msgs::msg::Point_<ContainerAllocator> & _arg)
  {
    this->position = _arg;
    return *this;
  }
  Type & set__yaw(
    const float & _arg)
  {
    this->yaw = _arg;
    return *this;
  }
  Type & set__hits(
    const uint32_t & _arg)
  {
    this->hits = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t STATUS_TENTATIVE =
    0u;
  static constexpr uint8_t STATUS_CONFIRMED =
    1u;
  static constexpr uint8_t STATUS_PICKED =
    2u;

  // pointer types
  using RawPtr =
    robot_msgs::msg::TargetObject_<ContainerAllocator> *;
  using ConstRawPtr =
    const robot_msgs::msg::TargetObject_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      robot_msgs::msg::TargetObject_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      robot_msgs::msg::TargetObject_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__robot_msgs__msg__TargetObject
    std::shared_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__robot_msgs__msg__TargetObject
    std::shared_ptr<robot_msgs::msg::TargetObject_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TargetObject_ & other) const
  {
    if (this->id != other.id) {
      return false;
    }
    if (this->status != other.status) {
      return false;
    }
    if (this->position != other.position) {
      return false;
    }
    if (this->yaw != other.yaw) {
      return false;
    }
    if (this->hits != other.hits) {
      return false;
    }
    return true;
  }
  bool operator!=(const TargetObject_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TargetObject_

// alias to use template instance with default allocator
using TargetObject =
  robot_msgs::msg::TargetObject_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t TargetObject_<ContainerAllocator>::STATUS_TENTATIVE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t TargetObject_<ContainerAllocator>::STATUS_CONFIRMED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t TargetObject_<ContainerAllocator>::STATUS_PICKED;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace robot_msgs

#endif  // ROBOT_MSGS__MSG__DETAIL__TARGET_OBJECT__STRUCT_HPP_
