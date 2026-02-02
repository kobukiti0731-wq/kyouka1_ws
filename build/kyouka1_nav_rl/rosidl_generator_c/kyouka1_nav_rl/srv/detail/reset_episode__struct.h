// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from kyouka1_nav_rl:srv/ResetEpisode.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__STRUCT_H_
#define KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/ResetEpisode in the package kyouka1_nav_rl.
typedef struct kyouka1_nav_rl__srv__ResetEpisode_Request
{
  uint8_t structure_needs_at_least_one_member;
} kyouka1_nav_rl__srv__ResetEpisode_Request;

// Struct for a sequence of kyouka1_nav_rl__srv__ResetEpisode_Request.
typedef struct kyouka1_nav_rl__srv__ResetEpisode_Request__Sequence
{
  kyouka1_nav_rl__srv__ResetEpisode_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} kyouka1_nav_rl__srv__ResetEpisode_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/ResetEpisode in the package kyouka1_nav_rl.
typedef struct kyouka1_nav_rl__srv__ResetEpisode_Response
{
  bool ok;
  rosidl_runtime_c__String message;
} kyouka1_nav_rl__srv__ResetEpisode_Response;

// Struct for a sequence of kyouka1_nav_rl__srv__ResetEpisode_Response.
typedef struct kyouka1_nav_rl__srv__ResetEpisode_Response__Sequence
{
  kyouka1_nav_rl__srv__ResetEpisode_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} kyouka1_nav_rl__srv__ResetEpisode_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__RESET_EPISODE__STRUCT_H_
