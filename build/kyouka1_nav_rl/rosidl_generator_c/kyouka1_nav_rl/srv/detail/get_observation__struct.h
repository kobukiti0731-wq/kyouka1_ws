// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__STRUCT_H_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/GetObservation in the package kyouka1_nav_rl.
typedef struct kyouka1_nav_rl__srv__GetObservation_Request
{
  uint8_t structure_needs_at_least_one_member;
} kyouka1_nav_rl__srv__GetObservation_Request;

// Struct for a sequence of kyouka1_nav_rl__srv__GetObservation_Request.
typedef struct kyouka1_nav_rl__srv__GetObservation_Request__Sequence
{
  kyouka1_nav_rl__srv__GetObservation_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} kyouka1_nav_rl__srv__GetObservation_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'obs'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in srv/GetObservation in the package kyouka1_nav_rl.
typedef struct kyouka1_nav_rl__srv__GetObservation_Response
{
  rosidl_runtime_c__float__Sequence obs;
  bool ok;
} kyouka1_nav_rl__srv__GetObservation_Response;

// Struct for a sequence of kyouka1_nav_rl__srv__GetObservation_Response.
typedef struct kyouka1_nav_rl__srv__GetObservation_Response__Sequence
{
  kyouka1_nav_rl__srv__GetObservation_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} kyouka1_nav_rl__srv__GetObservation_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__STRUCT_H_
