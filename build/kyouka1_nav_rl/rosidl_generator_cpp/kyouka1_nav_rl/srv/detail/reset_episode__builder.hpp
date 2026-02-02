// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from kyouka1_nav_rl:srv/ResetEpisode.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__BUILDER_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "kyouka1_nav_rl/srv/detail/reset_episode__struct.hpp"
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
auto build<::kyouka1_nav_rl::srv::ResetEpisode_Request>()
{
  return ::kyouka1_nav_rl::srv::ResetEpisode_Request(rosidl_runtime_cpp::MessageInitialization::ZERO);
}

}  // namespace kyouka1_nav_rl


namespace kyouka1_nav_rl
{

namespace srv
{

namespace builder
{

class Init_ResetEpisode_Response_message
{
public:
  explicit Init_ResetEpisode_Response_message(::kyouka1_nav_rl::srv::ResetEpisode_Response & msg)
  : msg_(msg)
  {}
  ::kyouka1_nav_rl::srv::ResetEpisode_Response message(::kyouka1_nav_rl::srv::ResetEpisode_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::ResetEpisode_Response msg_;
};

class Init_ResetEpisode_Response_ok
{
public:
  Init_ResetEpisode_Response_ok()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ResetEpisode_Response_message ok(::kyouka1_nav_rl::srv::ResetEpisode_Response::_ok_type arg)
  {
    msg_.ok = std::move(arg);
    return Init_ResetEpisode_Response_message(msg_);
  }

private:
  ::kyouka1_nav_rl::srv::ResetEpisode_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::kyouka1_nav_rl::srv::ResetEpisode_Response>()
{
  return kyouka1_nav_rl::srv::builder::Init_ResetEpisode_Response_ok();
}

}  // namespace kyouka1_nav_rl

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__BUILDER_HPP_
