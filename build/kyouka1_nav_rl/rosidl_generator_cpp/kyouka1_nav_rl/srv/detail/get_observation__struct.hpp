// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__STRUCT_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Request __attribute__((deprecated))
#else
# define DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Request __declspec(deprecated)
#endif

namespace kyouka1_nav_rl
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct GetObservation_Request_
{
  using Type = GetObservation_Request_<ContainerAllocator>;

  explicit GetObservation_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  explicit GetObservation_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Request
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Request
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GetObservation_Request_ & other) const
  {
    if (this->structure_needs_at_least_one_member != other.structure_needs_at_least_one_member) {
      return false;
    }
    return true;
  }
  bool operator!=(const GetObservation_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GetObservation_Request_

// alias to use template instance with default allocator
using GetObservation_Request =
  kyouka1_nav_rl::srv::GetObservation_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace kyouka1_nav_rl


#ifndef _WIN32
# define DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Response __attribute__((deprecated))
#else
# define DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Response __declspec(deprecated)
#endif

namespace kyouka1_nav_rl
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct GetObservation_Response_
{
  using Type = GetObservation_Response_<ContainerAllocator>;

  explicit GetObservation_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->ok = false;
    }
  }

  explicit GetObservation_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->ok = false;
    }
  }

  // field types and members
  using _obs_type =
    std::vector<float, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<float>>;
  _obs_type obs;
  using _ok_type =
    bool;
  _ok_type ok;

  // setters for named parameter idiom
  Type & set__obs(
    const std::vector<float, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<float>> & _arg)
  {
    this->obs = _arg;
    return *this;
  }
  Type & set__ok(
    const bool & _arg)
  {
    this->ok = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Response
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__kyouka1_nav_rl__srv__GetObservation_Response
    std::shared_ptr<kyouka1_nav_rl::srv::GetObservation_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GetObservation_Response_ & other) const
  {
    if (this->obs != other.obs) {
      return false;
    }
    if (this->ok != other.ok) {
      return false;
    }
    return true;
  }
  bool operator!=(const GetObservation_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GetObservation_Response_

// alias to use template instance with default allocator
using GetObservation_Response =
  kyouka1_nav_rl::srv::GetObservation_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace kyouka1_nav_rl
{

namespace srv
{

struct GetObservation
{
  using Request = kyouka1_nav_rl::srv::GetObservation_Request;
  using Response = kyouka1_nav_rl::srv::GetObservation_Response;
};

}  // namespace srv

}  // namespace kyouka1_nav_rl

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__STRUCT_HPP_
