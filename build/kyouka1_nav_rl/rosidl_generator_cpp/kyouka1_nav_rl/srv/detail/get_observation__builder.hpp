// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__BUILDER_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "kyouka1_nav_rl/srv/detail/get_observation__struct.hpp"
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
auto build<::kyouka1_nav_rl::srv::GetObservation_Request>()
{
  return ::kyouka1_nav_rl::srv::GetObservation_Request(rosidl_runtime_cpp::MessageInitialization::ZERO);
}

}  // namespace kyouka1_nav_rl


namespace kyouka1_nav_rl
{

namespace srv
{

namespace builder
{

class Init_GetObservation_Response_ok
{
public:
  explicit Init_GetObservation_Response_ok(::kyouka1_nav_rl::srv::GetObservation_Response & msg)
  : msg_(msg)
  {}
  ::kyouka1_nav_rl::srv::GetObservation_Response ok(::kyouka1_nav_rl::srv::GetObservation_Response::_ok_type arg)
  {
    msg_.ok = std::move(arg);
    return std::move(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetObservation_Response msg_;
};

class Init_GetObservation_Response_obs
{
public:
  Init_GetObservation_Response_obs()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_GetObservation_Response_ok obs(::kyouka1_nav_rl::srv::GetObservation_Response::_obs_type arg)
  {
    msg_.obs = std::move(arg);
    return Init_GetObservation_Response_ok(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::GetObservation_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::kyouka1_nav_rl::srv::GetObservation_Response>()
{
  return kyouka1_nav_rl::srv::builder::Init_GetObservation_Response_obs();
}

}  // namespace kyouka1_nav_rl

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__BUILDER_HPP_
