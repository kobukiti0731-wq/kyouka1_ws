// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from kyouka1_nav_rl:srv/ResetEpisode.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__STRUCT_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Request __attribute__((deprecated))
#else
# define DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Request __declspec(deprecated)
#endif

namespace kyouka1_nav_rl
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct ResetEpisode_Request_
{
  using Type = ResetEpisode_Request_<ContainerAllocator>;

  explicit ResetEpisode_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  explicit ResetEpisode_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Request
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Request
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ResetEpisode_Request_ & other) const
  {
    if (this->structure_needs_at_least_one_member != other.structure_needs_at_least_one_member) {
      return false;
    }
    return true;
  }
  bool operator!=(const ResetEpisode_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ResetEpisode_Request_

// alias to use template instance with default allocator
using ResetEpisode_Request =
  kyouka1_nav_rl::srv::ResetEpisode_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace kyouka1_nav_rl


#ifndef _WIN32
# define DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Response __attribute__((deprecated))
#else
# define DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Response __declspec(deprecated)
#endif

namespace kyouka1_nav_rl
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct ResetEpisode_Response_
{
  using Type = ResetEpisode_Response_<ContainerAllocator>;

  explicit ResetEpisode_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->ok = false;
      this->message = "";
    }
  }

  explicit ResetEpisode_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : message(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->ok = false;
      this->message = "";
    }
  }

  // field types and members
  using _ok_type =
    bool;
  _ok_type ok;
  using _message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _message_type message;

  // setters for named parameter idiom
  Type & set__ok(
    const bool & _arg)
  {
    this->ok = _arg;
    return *this;
  }
  Type & set__message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->message = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Response
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__kyouka1_nav_rl__srv__ResetEpisode_Response
    std::shared_ptr<kyouka1_nav_rl::srv::ResetEpisode_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ResetEpisode_Response_ & other) const
  {
    if (this->ok != other.ok) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    return true;
  }
  bool operator!=(const ResetEpisode_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ResetEpisode_Response_

// alias to use template instance with default allocator
using ResetEpisode_Response =
  kyouka1_nav_rl::srv::ResetEpisode_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace kyouka1_nav_rl
{

namespace srv
{

struct ResetEpisode
{
  using Request = kyouka1_nav_rl::srv::ResetEpisode_Request;
  using Response = kyouka1_nav_rl::srv::ResetEpisode_Response;
};

}  // namespace srv

}  // namespace kyouka1_nav_rl

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__STRUCT_HPP_
