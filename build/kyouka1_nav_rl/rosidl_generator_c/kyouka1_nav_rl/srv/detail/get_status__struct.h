// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from kyouka1_nav_rl:srv/GetStatus.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__STRUCT_H_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/GetStatus in the package kyouka1_nav_rl.
typedef struct kyouka1_nav_rl__srv__GetStatus_Request
{
  uint8_t structure_needs_at_least_one_member;
} kyouka1_nav_rl__srv__GetStatus_Request;

// Struct for a sequence of kyouka1_nav_rl__srv__GetStatus_Request.
typedef struct kyouka1_nav_rl__srv__GetStatus_Request__Sequence
{
  kyouka1_nav_rl__srv__GetStatus_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} kyouka1_nav_rl__srv__GetStatus_Request__Sequence;


// Constants defined in the message

/// Struct defined in srv/GetStatus in the package kyouka1_nav_rl.
typedef struct kyouka1_nav_rl__srv__GetStatus_Response
{
  bool is_success;
  bool is_collision;
  bool is_timeout;
  float dg;
  float min_scan;
  int32_t step;
} kyouka1_nav_rl__srv__GetStatus_Response;

// Struct for a sequence of kyouka1_nav_rl__srv__GetStatus_Response.
typedef struct kyouka1_nav_rl__srv__GetStatus_Response__Sequence
{
  kyouka1_nav_rl__srv__GetStatus_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} kyouka1_nav_rl__srv__GetStatus_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_STATUS__STRUCT_H_
