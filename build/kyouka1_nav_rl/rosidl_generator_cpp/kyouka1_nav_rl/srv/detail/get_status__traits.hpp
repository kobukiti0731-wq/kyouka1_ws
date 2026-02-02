// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from kyouka1_nav_rl:srv/GetStatus.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__TRAITS_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "kyouka1_nav_rl/srv/detail/get_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace kyouka1_nav_rl
{

namespace srv
{

inline void to_flow_style_yaml(
  const GetStatus_Request & msg,
  std::ostream & out)
{
  (void)msg;
  out << "null";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GetStatus_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  (void)msg;
  (void)indentation;
  out << "null\n";
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GetStatus_Request & msg, bool use_flow_style = false)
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
  const kyouka1_nav_rl::srv::GetStatus_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  kyouka1_nav_rl::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use kyouka1_nav_rl::srv::to_yaml() instead")]]
inline std::string to_yaml(const kyouka1_nav_rl::srv::GetStatus_Request & msg)
{
  return kyouka1_nav_rl::srv::to_yaml(msg);
}

template<>
inline const char * data_type<kyouka1_nav_rl::srv::GetStatus_Request>()
{
  return "kyouka1_nav_rl::srv::GetStatus_Request";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::GetStatus_Request>()
{
  return "kyouka1_nav_rl/srv/GetStatus_Request";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::GetStatus_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::GetStatus_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<kyouka1_nav_rl::srv::GetStatus_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace kyouka1_nav_rl
{

namespace srv
{

inline void to_flow_style_yaml(
  const GetStatus_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: is_success
  {
    out << "is_success: ";
    rosidl_generator_traits::value_to_yaml(msg.is_success, out);
    out << ", ";
  }

  // member: is_collision
  {
    out << "is_collision: ";
    rosidl_generator_traits::value_to_yaml(msg.is_collision, out);
    out << ", ";
  }

  // member: is_timeout
  {
    out << "is_timeout: ";
    rosidl_generator_traits::value_to_yaml(msg.is_timeout, out);
    out << ", ";
  }

  // member: dg
  {
    out << "dg: ";
    rosidl_generator_traits::value_to_yaml(msg.dg, out);
    out << ", ";
  }

  // member: min_scan
  {
    out << "min_scan: ";
    rosidl_generator_traits::value_to_yaml(msg.min_scan, out);
    out << ", ";
  }

  // member: step
  {
    out << "step: ";
    rosidl_generator_traits::value_to_yaml(msg.step, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GetStatus_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: is_success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_success: ";
    rosidl_generator_traits::value_to_yaml(msg.is_success, out);
    out << "\n";
  }

  // member: is_collision
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_collision: ";
    rosidl_generator_traits::value_to_yaml(msg.is_collision, out);
    out << "\n";
  }

  // member: is_timeout
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_timeout: ";
    rosidl_generator_traits::value_to_yaml(msg.is_timeout, out);
    out << "\n";
  }

  // member: dg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dg: ";
    rosidl_generator_traits::value_to_yaml(msg.dg, out);
    out << "\n";
  }

  // member: min_scan
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "min_scan: ";
    rosidl_generator_traits::value_to_yaml(msg.min_scan, out);
    out << "\n";
  }

  // member: step
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "step: ";
    rosidl_generator_traits::value_to_yaml(msg.step, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GetStatus_Response & msg, bool use_flow_style = false)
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
  const kyouka1_nav_rl::srv::GetStatus_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  kyouka1_nav_rl::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use kyouka1_nav_rl::srv::to_yaml() instead")]]
inline std::string to_yaml(const kyouka1_nav_rl::srv::GetStatus_Response & msg)
{
  return kyouka1_nav_rl::srv::to_yaml(msg);
}

template<>
inline const char * data_type<kyouka1_nav_rl::srv::GetStatus_Response>()
{
  return "kyouka1_nav_rl::srv::GetStatus_Response";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::GetStatus_Response>()
{
  return "kyouka1_nav_rl/srv/GetStatus_Response";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::GetStatus_Response>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::GetStatus_Response>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<kyouka1_nav_rl::srv::GetStatus_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<kyouka1_nav_rl::srv::GetStatus>()
{
  return "kyouka1_nav_rl::srv::GetStatus";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::GetStatus>()
{
  return "kyouka1_nav_rl/srv/GetStatus";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::GetStatus>
  : std::integral_constant<
    bool,
    has_fixed_size<kyouka1_nav_rl::srv::GetStatus_Request>::value &&
    has_fixed_size<kyouka1_nav_rl::srv::GetStatus_Response>::value
  >
{
};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::GetStatus>
  : std::integral_constant<
    bool,
    has_bounded_size<kyouka1_nav_rl::srv::GetStatus_Request>::value &&
    has_bounded_size<kyouka1_nav_rl::srv::GetStatus_Response>::value
  >
{
};

template<>
struct is_service<kyouka1_nav_rl::srv::GetStatus>
  : std::true_type
{
};

template<>
struct is_service_request<kyouka1_nav_rl::srv::GetStatus_Request>
  : std::true_type
{
};

template<>
struct is_service_response<kyouka1_nav_rl::srv::GetStatus_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__TRAITS_HPP_
