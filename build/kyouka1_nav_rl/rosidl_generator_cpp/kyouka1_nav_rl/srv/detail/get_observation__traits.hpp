// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__TRAITS_HPP_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "kyouka1_nav_rl/srv/detail/get_observation__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace kyouka1_nav_rl
{

namespace srv
{

inline void to_flow_style_yaml(
  const GetObservation_Request & msg,
  std::ostream & out)
{
  (void)msg;
  out << "null";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GetObservation_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  (void)msg;
  (void)indentation;
  out << "null\n";
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GetObservation_Request & msg, bool use_flow_style = false)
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
  const kyouka1_nav_rl::srv::GetObservation_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  kyouka1_nav_rl::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use kyouka1_nav_rl::srv::to_yaml() instead")]]
inline std::string to_yaml(const kyouka1_nav_rl::srv::GetObservation_Request & msg)
{
  return kyouka1_nav_rl::srv::to_yaml(msg);
}

template<>
inline const char * data_type<kyouka1_nav_rl::srv::GetObservation_Request>()
{
  return "kyouka1_nav_rl::srv::GetObservation_Request";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::GetObservation_Request>()
{
  return "kyouka1_nav_rl/srv/GetObservation_Request";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::GetObservation_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::GetObservation_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<kyouka1_nav_rl::srv::GetObservation_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace kyouka1_nav_rl
{

namespace srv
{

inline void to_flow_style_yaml(
  const GetObservation_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: obs
  {
    if (msg.obs.size() == 0) {
      out << "obs: []";
    } else {
      out << "obs: [";
      size_t pending_items = msg.obs.size();
      for (auto item : msg.obs) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: ok
  {
    out << "ok: ";
    rosidl_generator_traits::value_to_yaml(msg.ok, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GetObservation_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: obs
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.obs.size() == 0) {
      out << "obs: []\n";
    } else {
      out << "obs:\n";
      for (auto item : msg.obs) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: ok
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ok: ";
    rosidl_generator_traits::value_to_yaml(msg.ok, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GetObservation_Response & msg, bool use_flow_style = false)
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
  const kyouka1_nav_rl::srv::GetObservation_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  kyouka1_nav_rl::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use kyouka1_nav_rl::srv::to_yaml() instead")]]
inline std::string to_yaml(const kyouka1_nav_rl::srv::GetObservation_Response & msg)
{
  return kyouka1_nav_rl::srv::to_yaml(msg);
}

template<>
inline const char * data_type<kyouka1_nav_rl::srv::GetObservation_Response>()
{
  return "kyouka1_nav_rl::srv::GetObservation_Response";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::GetObservation_Response>()
{
  return "kyouka1_nav_rl/srv/GetObservation_Response";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::GetObservation_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::GetObservation_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<kyouka1_nav_rl::srv::GetObservation_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<kyouka1_nav_rl::srv::GetObservation>()
{
  return "kyouka1_nav_rl::srv::GetObservation";
}

template<>
inline const char * name<kyouka1_nav_rl::srv::GetObservation>()
{
  return "kyouka1_nav_rl/srv/GetObservation";
}

template<>
struct has_fixed_size<kyouka1_nav_rl::srv::GetObservation>
  : std::integral_constant<
    bool,
    has_fixed_size<kyouka1_nav_rl::srv::GetObservation_Request>::value &&
    has_fixed_size<kyouka1_nav_rl::srv::GetObservation_Response>::value
  >
{
};

template<>
struct has_bounded_size<kyouka1_nav_rl::srv::GetObservation>
  : std::integral_constant<
    bool,
    has_bounded_size<kyouka1_nav_rl::srv::GetObservation_Request>::value &&
    has_bounded_size<kyouka1_nav_rl::srv::GetObservation_Response>::value
  >
{
};

template<>
struct is_service<kyouka1_nav_rl::srv::GetObservation>
  : std::true_type
{
};

template<>
struct is_service_request<kyouka1_nav_rl::srv::GetObservation_Request>
  : std::true_type
{
};

template<>
struct is_service_response<kyouka1_nav_rl::srv::GetObservation_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__TRAITS_HPP_
