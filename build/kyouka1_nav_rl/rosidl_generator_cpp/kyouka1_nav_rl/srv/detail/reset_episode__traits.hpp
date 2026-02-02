// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from kyouka1_nav_rl:srv/ResetEpisode.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__TRAITS_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "kyouka1_nav_rl/srv/detail/reset_episode__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace kyouka1_nav_rl
{

namespace srv
{

inline void to_flow_style_yaml(
  const ResetEpisode_Request & msg,
  std::ostream & out)
{
  (void)msg;
  out << "null";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ResetEpisode_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  (void)msg;
  (void)indentation;
  out << "null\n";
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ResetEpisode_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace rosidl_generator_traits
{

[[deprecated("use kyouka1_nav_rl::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const kyouka1_nav_rl::srv::ResetEpisode_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  kyouka1_nav_rl::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use kyouka1_nav_rl::srv::to_yaml() instead")]]
inline std::string to_yaml(const kyouka1_nav_rl::srv::ResetEpisode_Request & msg)
{
  return kyouka1_nav_rl::srv::to_yaml(msg);
}

template<>
inline const char * data_type<kyouka1_nav_rl::srv::ResetEpisode_Request>()
{
  return "kyouka1_nav_rl::srv::ResetEpisode_Request";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::ResetEpisode_Request>()
{
  return "kyouka1_nav_rl/srv/ResetEpisode_Request";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::ResetEpisode_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::ResetEpisode_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<kyouka1_nav_rl::srv::ResetEpisode_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace kyouka1_nav_rl
{

namespace srv
{

inline void to_flow_style_yaml(
  const ResetEpisode_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: ok
  {
    out << "ok: ";
    rosidl_generator_traits::value_to_yaml(msg.ok, out);
    out << ", ";
  }

  // member: message
  {
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ResetEpisode_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: ok
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ok: ";
    rosidl_generator_traits::value_to_yaml(msg.ok, out);
    out << "\n";
  }

  // member: message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ResetEpisode_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace rosidl_generator_traits
{

[[deprecated("use kyouka1_nav_rl::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const kyouka1_nav_rl::srv::ResetEpisode_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  kyouka1_nav_rl::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use kyouka1_nav_rl::srv::to_yaml() instead")]]
inline std::string to_yaml(const kyouka1_nav_rl::srv::ResetEpisode_Response & msg)
{
  return kyouka1_nav_rl::srv::to_yaml(msg);
}

template<>
inline const char * data_type<kyouka1_nav_rl::srv::ResetEpisode_Response>()
{
  return "kyouka1_nav_rl::srv::ResetEpisode_Response";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::ResetEpisode_Response>()
{
  return "kyouka1_nav_rl/srv/ResetEpisode_Response";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::ResetEpisode_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::ResetEpisode_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<kyouka1_nav_rl::srv::ResetEpisode_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<kyouka1_nav_rl::srv::ResetEpisode>()
{
  return "kyouka1_nav_rl::srv::ResetEpisode";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::ResetEpisode>()
{
  return "kyouka1_nav_rl/srv/ResetEpisode";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::ResetEpisode>
  : std::integral_constant<
    bool,
    has_fixed_size<kyouka1_nav_rl::srv::ResetEpisode_Request>::value &&
    has_fixed_size<kyouka1_nav_rl::srv::ResetEpisode_Response>::value
  >
{
};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::ResetEpisode>
  : std::integral_constant<
    bool,
    has_bounded_size<kyouka1_nav_rl::srv::ResetEpisode_Request>::value &&
    has_bounded_size<kyouka1_nav_rl::srv::ResetEpisode_Response>::value
  >
{
};

template<>
struct is_service<kyouka1_nav_rl::srv::ResetEpisode>
  : std::true_type
{
};

template<>
struct is_service_request<kyouka1_nav_rl::srv::ResetEpisode_Request>
  : std::true_type
{
};

template<>
struct is_service_response<kyouka1_nav_rl::srv::ResetEpisode_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__TRAITS_HPP_
