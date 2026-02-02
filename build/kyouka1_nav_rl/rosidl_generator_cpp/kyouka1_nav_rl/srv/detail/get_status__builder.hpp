// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from kyouka1_nav_rl:srv/GetStatus.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__BUILDER_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "kyouka1_nav_rl/srv/detail/get_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace kyouka1_nav_rl
{

namespace srv
{


}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::kyouka1_nav_rl::srv::GetStatus_Request>()
{
  return ::kyouka1_nav_rl::srv::GetStatus_Request(rosidl_runtime_cpp::MessageInitialization::ZERO);
}

}  // namespace kyouka1_nav_rl


namespace kyouka1_nav_rl
{

namespace srv
{

namespace builder
{

class Init_GetStatus_Response_step
{
public:
  explicit Init_GetStatus_Response_step(::kyouka1_nav_rl::srv::GetStatus_Response & msg)
  : msg_(msg)
  {}
  ::kyouka1_nav_rl::srv::GetStatus_Response step(::kyouka1_nav_rl::srv::GetStatus_Response::_step_type arg)
  {
    msg_.step = std::move(arg);
    return std::move(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetStatus_Response msg_;
};

class Init_GetStatus_Response_min_scan
{
public:
  explicit Init_GetStatus_Response_min_scan(::kyouka1_nav_rl::srv::GetStatus_Response & msg)
  : msg_(msg)
  {}
  Init_GetStatus_Response_step min_scan(::kyouka1_nav_rl::srv::GetStatus_Response::_min_scan_type arg)
  {
    msg_.min_scan = std::move(arg);
    return Init_GetStatus_Response_step(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetStatus_Response msg_;
};

class Init_GetStatus_Response_dg
{
public:
  explicit Init_GetStatus_Response_dg(::kyouka1_nav_rl::srv::GetStatus_Response & msg)
  : msg_(msg)
  {}
  Init_GetStatus_Response_min_scan dg(::kyouka1_nav_rl::srv::GetStatus_Response::_dg_type arg)
  {
    msg_.dg = std::move(arg);
    return Init_GetStatus_Response_min_scan(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetStatus_Response msg_;
};

class Init_GetStatus_Response_is_timeout
{
public:
  explicit Init_GetStatus_Response_is_timeout(::kyouka1_nav_rl::srv::GetStatus_Response & msg)
  : msg_(msg)
  {}
  Init_GetStatus_Response_dg is_timeout(::kyouka1_nav_rl::srv::GetStatus_Response::_is_timeout_type arg)
  {
    msg_.is_timeout = std::move(arg);
    return Init_GetStatus_Response_dg(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetStatus_Response msg_;
};

class Init_GetStatus_Response_is_collision
{
public:
  explicit Init_GetStatus_Response_is_collision(::kyouka1_nav_rl::srv::GetStatus_Response & msg)
  : msg_(msg)
  {}
  Init_GetStatus_Response_is_timeout is_collision(::kyouka1_nav_rl::srv::GetStatus_Response::_is_collision_type arg)
  {
    msg_.is_collision = std::move(arg);
    return Init_GetStatus_Response_is_timeout(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetStatus_Response msg_;
};

class Init_GetStatus_Response_is_success
{
public:
  Init_GetStatus_Response_is_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_GetStatus_Response_is_collision is_success(::kyouka1_nav_rl::srv::GetStatus_Response::_is_success_type arg)
  {
    msg_.is_success = std::move(arg);
    return Init_GetStatus_Response_is_collision(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetStatus_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::kyouka1_nav_rl::srv::GetStatus_Response>()
{
  return kyouka1_nav_rl::srv::builder::Init_GetStatus_Response_is_success();
}

}  // namespace kyouka1_nav_rl

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__BUILDER_HPP_
