// generated from
// rosidl_typesupport_fastrtps_c/resource/rosidl_typesupport_fastrtps_c__visibility_control.h.in
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__MSG__ROSIDL_TYPESUPPORT_FASTRTPS_C__VISIBILITY_CONTROL_H_
#define KYOUKA1_NAV_RL__MSG__ROSIDL_TYPESUPPORT_FASTRTPS_C__VISIBILITY_CONTROL_H_

#if __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_EXPORT_kyouka1_nav_rl __attribute__ ((dllexport))
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_kyouka1_nav_rl __attribute__ ((dllimport))
  #else
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_EXPORT_kyouka1_nav_rl __declspec(dllexport)
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_kyouka1_nav_rl __declspec(dllimport)
  #endif
  #ifdef ROSIDL_TYPESUPPORT_FASTRTPS_C_BUILDING_DLL_kyouka1_nav_rl
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_kyouka1_nav_rl ROSIDL_TYPESUPPORT_FASTRTPS_C_EXPORT_kyouka1_nav_rl
  #else
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_kyouka1_nav_rl ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_kyouka1_nav_rl
  #endif
#else
  #define ROSIDL_TYPESUPPORT_FASTRTPS_C_EXPORT_kyouka1_nav_rl __attribute__ ((visibility("default")))
  #define ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_kyouka1_nav_rl
  #if __GNUC__ >= 4
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_kyouka1_nav_rl __attribute__ ((visibility("default")))
  #else
    #define ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_kyouka1_nav_rl
  #endif
#endif

#if __cplusplus
}
#endif

#endif  // KYOUKA1_NAV_RL__MSG__ROSIDL_TYPESUPPORT_FASTRTPS_C__VISIBILITY_CONTROL_H_
