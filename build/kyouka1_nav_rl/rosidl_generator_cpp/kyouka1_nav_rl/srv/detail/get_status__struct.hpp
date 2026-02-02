// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from kyouka1_nav_rl:srv/GetStatus.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__STRUCT_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Request __attribute__((deprecated))
#else
# define DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Request __declspec(deprecated)
#endif

namespace kyouka1_nav_rl
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct GetStatus_Request_
{
  using Type = GetStatus_Request_<ContainerAllocator>;

  explicit GetStatus_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  explicit GetStatus_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  // field types and members
  using _structure_needs_at_least_one_member_type =
    uint8_t;
  _structure_needs_at_least_one_member_type structure_needs_at_least_one_member;


  // constant declarations

  // pointer types
  using RawPtr =
    kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Request
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Request
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GetStatus_Request_ & other) const
  {
    if (this->structure_needs_at_least_one_member != other.structure_needs_at_least_one_member) {
      return false;
    }
    return true;
  }
  bool operator!=(const GetStatus_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GetStatus_Request_

// alias to use template instance with default allocator
using GetStatus_Request =
  kyouka1_nav_rl::srv::GetStatus_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace kyouka1_nav_rl


#ifndef _WIN32
# define DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Response __attribute__((deprecated))
#else
# define DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Response __declspec(deprecated)
#endif

namespace kyouka1_nav_rl
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct GetStatus_Response_
{
  using Type = GetStatus_Response_<ContainerAllocator>;

  explicit GetStatus_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->is_success = false;
      this->is_collision = false;
      this->is_timeout = false;
      this->dg = 0.0f;
      this->min_scan = 0.0f;
      this->step = 0l;
    }
  }

  explicit GetStatus_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->is_success = false;
      this->is_collision = false;
      this->is_timeout = false;
      this->dg = 0.0f;
      this->min_scan = 0.0f;
      this->step = 0l;
    }
  }

  // field types and members
  using _is_success_type =
    bool;
  _is_success_type is_success;
  using _is_collision_type =
    bool;
  _is_collision_type is_collision;
  using _is_timeout_type =
    bool;
  _is_timeout_type is_timeout;
  using _dg_type =
    float;
  _dg_type dg;
  using _min_scan_type =
    float;
  _min_scan_type min_scan;
  using _step_type =
    int32_t;
  _step_type step;

  // setters for named parameter idiom
  Type & set__is_success(
    const bool & _arg)
  {
    this->is_success = _arg;
    return *this;
  }
  Type & set__is_collision(
    const bool & _arg)
  {
    this->is_collision = _arg;
    return *this;
  }
  Type & set__is_timeout(
    const bool & _arg)
  {
    this->is_timeout = _arg;
    return *this;
  }
  Type & set__dg(
    const float & _arg)
  {
    this->dg = _arg;
    return *this;
  }
  Type & set__min_scan(
    const float & _arg)
  {
    this->min_scan = _arg;
    return *this;
  }
  Type & set__step(
    const int32_t & _arg)
  {
    this->step = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Response
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetStatus_Response
    std::shared_ptr<kyouka1_nav_rl::srv::GetStatus_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GetStatus_Response_ & other) const
  {
    if (this->is_success != other.is_success) {
      return false;
    }
    if (this->is_collision != other.is_collision) {
      return false;
    }
    if (this->is_timeout != other.is_timeout) {
      return false;
    }
    if (this->dg != other.dg) {
      return false;
    }
    if (this->min_scan != other.min_scan) {
      return false;
    }
    if (this->step != other.step) {
      return false;
    }
    return true;
  }
  bool operator!=(const GetStatus_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GetStatus_Response_

// alias to use template instance with default allocator
using GetStatus_Response =
  kyouka1_nav_rl::srv::GetStatus_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace kyouka1_nav_rl
{

namespace srv
{

struct GetStatus
{
  using Request = kyouka1_nav_rl::srv::GetStatus_Request;
  using Response = kyouka1_nav_rl::srv::GetStatus_Response;
};

}  // namespace srv

}  // namespace kyouka1_nav_rl

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__STRUCT_HPP_
