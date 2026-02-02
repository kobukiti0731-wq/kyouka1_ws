// generated from rosidl_generator_cpp/resource/rosidl_generator_cpp__visibility_control.hpp.in
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
#define KYOUKA1_NAV_RL__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_

#ifdef __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define ROSIDL_GENERATOR_CPP_EXPORT_kyouka1_nav_rl __attribute__ ((dllexport))
    #define ROSIDL_GENERATOR_CPP_IMPORT_kyouka1_nav_rl __attribute__ ((dllimport))
  #else
    #define ROSIDL_GENERATOR_CPP_EXPORT_kyouka1_nav_rl __declspec(dllexport)
    #define ROSIDL_GENERATOR_CPP_IMPORT_kyouka1_nav_rl __declspec(dllimport)
  #endif
  #ifdef ROSIDL_GENERATOR_CPP_BUILDING_DLL_kyouka1_nav_rl
    #define ROSIDL_GENERATOR_CPP_PUBLIC_kyouka1_nav_rl ROSIDL_GENERATOR_CPP_EXPORT_kyouka1_nav_rl
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_kyouka1_nav_rl ROSIDL_GENERATOR_CPP_IMPORT_kyouka1_nav_rl
  #endif
#else
  #define ROSIDL_GENERATOR_CPP_EXPORT_kyouka1_nav_rl __attribute__ ((visibility("default")))
  #define ROSIDL_GENERATOR_CPP_IMPORT_kyouka1_nav_rl
  #if __GNUC__ >= 4
    #define ROSIDL_GENERATOR_CPP_PUBLIC_kyouka1_nav_rl __attribute__ ((visibility("default")))
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_kyouka1_nav_rl
  #endif
#endif

#ifdef __cplusplus
}
#endif

#endif  // KYOUKA1_NAV_RL__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
