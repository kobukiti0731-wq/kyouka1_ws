// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice

#ifndef KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__FUNCTIONS_H_
#define KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "kyouka1_nav_rl/msg/rosidl_generator_c__visibility_control.h"

#include "kyouka1_nav_rl/srv/detail/get_observation__struct.h"

/// Initialize srv/GetObservation message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * kyouka1_nav_rl__srv__GetObservation_Request
 * )) before or use
 * kyouka1_nav_rl__srv__GetObservation_Request__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Request__init(kyouka1_nav_rl__srv__GetObservation_Request * msg);

/// Finalize srv/GetObservation message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Request__fini(kyouka1_nav_rl__srv__GetObservation_Request * msg);

/// Create srv/GetObservation message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * kyouka1_nav_rl__srv__GetObservation_Request__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
kyouka1_nav_rl__srv__GetObservation_Request *
kyouka1_nav_rl__srv__GetObservation_Request__create();

/// Destroy srv/GetObservation message.
/**
 * It calls
 * kyouka1_nav_rl__srv__GetObservation_Request__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Request__destroy(kyouka1_nav_rl__srv__GetObservation_Request * msg);

/// Check for srv/GetObservation message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Request__are_equal(const kyouka1_nav_rl__srv__GetObservation_Request * lhs, const kyouka1_nav_rl__srv__GetObservation_Request * rhs);

/// Copy a srv/GetObservation message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Request__copy(
  const kyouka1_nav_rl__srv__GetObservation_Request * input,
  kyouka1_nav_rl__srv__GetObservation_Request * output);

/// Initialize array of srv/GetObservation messages.
/**
 * It allocates the memory for the number of elements and calls
 * kyouka1_nav_rl__srv__GetObservation_Request__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__init(kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array, size_t size);

/// Finalize array of srv/GetObservation messages.
/**
 * It calls
 * kyouka1_nav_rl__srv__GetObservation_Request__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__fini(kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array);

/// Create array of srv/GetObservation messages.
/**
 * It allocates the memory for the array and calls
 * kyouka1_nav_rl__srv__GetObservation_Request__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
kyouka1_nav_rl__srv__GetObservation_Request__Sequence *
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__create(size_t size);

/// Destroy array of srv/GetObservation messages.
/**
 * It calls
 * kyouka1_nav_rl__srv__GetObservation_Request__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__destroy(kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array);

/// Check for srv/GetObservation message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__are_equal(const kyouka1_nav_rl__srv__GetObservation_Request__Sequence * lhs, const kyouka1_nav_rl__srv__GetObservation_Request__Sequence * rhs);

/// Copy an array of srv/GetObservation messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__copy(
  const kyouka1_nav_rl__srv__GetObservation_Request__Sequence * input,
  kyouka1_nav_rl__srv__GetObservation_Request__Sequence * output);

/// Initialize srv/GetObservation message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * kyouka1_nav_rl__srv__GetObservation_Response
 * )) before or use
 * kyouka1_nav_rl__srv__GetObservation_Response__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Response__init(kyouka1_nav_rl__srv__GetObservation_Response * msg);

/// Finalize srv/GetObservation message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Response__fini(kyouka1_nav_rl__srv__GetObservation_Response * msg);

/// Create srv/GetObservation message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * kyouka1_nav_rl__srv__GetObservation_Response__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
kyouka1_nav_rl__srv__GetObservation_Response *
kyouka1_nav_rl__srv__GetObservation_Response__create();

/// Destroy srv/GetObservation message.
/**
 * It calls
 * kyouka1_nav_rl__srv__GetObservation_Response__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Response__destroy(kyouka1_nav_rl__srv__GetObservation_Response * msg);

/// Check for srv/GetObservation message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Response__are_equal(const kyouka1_nav_rl__srv__GetObservation_Response * lhs, const kyouka1_nav_rl__srv__GetObservation_Response * rhs);

/// Copy a srv/GetObservation message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Response__copy(
  const kyouka1_nav_rl__srv__GetObservation_Response * input,
  kyouka1_nav_rl__srv__GetObservation_Response * output);

/// Initialize array of srv/GetObservation messages.
/**
 * It allocates the memory for the number of elements and calls
 * kyouka1_nav_rl__srv__GetObservation_Response__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__init(kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array, size_t size);

/// Finalize array of srv/GetObservation messages.
/**
 * It calls
 * kyouka1_nav_rl__srv__GetObservation_Response__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__fini(kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array);

/// Create array of srv/GetObservation messages.
/**
 * It allocates the memory for the array and calls
 * kyouka1_nav_rl__srv__GetObservation_Response__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
kyouka1_nav_rl__srv__GetObservation_Response__Sequence *
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__create(size_t size);

/// Destroy array of srv/GetObservation messages.
/**
 * It calls
 * kyouka1_nav_rl__srv__GetObservation_Response__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
void
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__destroy(kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array);

/// Check for srv/GetObservation message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__are_equal(const kyouka1_nav_rl__srv__GetObservation_Response__Sequence * lhs, const kyouka1_nav_rl__srv__GetObservation_Response__Sequence * rhs);

/// Copy an array of srv/GetObservation messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_kyouka1_nav_rl
bool
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__copy(
  const kyouka1_nav_rl__srv__GetObservation_Response__Sequence * input,
  kyouka1_nav_rl__srv__GetObservation_Response__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // KYOUKA1_NAV_RL__SRV__DETAIL__GET_OBSERVATION__FUNCTIONS_H_
