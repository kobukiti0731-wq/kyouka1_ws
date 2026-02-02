// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice
#include "kyouka1_nav_rl/srv/detail/get_observation__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

bool
kyouka1_nav_rl__srv__GetObservation_Request__init(kyouka1_nav_rl__srv__GetObservation_Request * msg)
{
  if (!msg) {
    return false;
  }
  // structure_needs_at_least_one_member
  return true;
}

void
kyouka1_nav_rl__srv__GetObservation_Request__fini(kyouka1_nav_rl__srv__GetObservation_Request * msg)
{
  if (!msg) {
    return;
  }
  // structure_needs_at_least_one_member
}

bool
kyouka1_nav_rl__srv__GetObservation_Request__are_equal(const kyouka1_nav_rl__srv__GetObservation_Request * lhs, const kyouka1_nav_rl__srv__GetObservation_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // structure_needs_at_least_one_member
  if (lhs->structure_needs_at_least_one_member != rhs->structure_needs_at_least_one_member) {
    return false;
  }
  return true;
}

bool
kyouka1_nav_rl__srv__GetObservation_Request__copy(
  const kyouka1_nav_rl__srv__GetObservation_Request * input,
  kyouka1_nav_rl__srv__GetObservation_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // structure_needs_at_least_one_member
  output->structure_needs_at_least_one_member = input->structure_needs_at_least_one_member;
  return true;
}

kyouka1_nav_rl__srv__GetObservation_Request *
kyouka1_nav_rl__srv__GetObservation_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  kyouka1_nav_rl__srv__GetObservation_Request * msg = (kyouka1_nav_rl__srv__GetObservation_Request *)allocator.allocate(sizeof(kyouka1_nav_rl__srv__GetObservation_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(kyouka1_nav_rl__srv__GetObservation_Request));
  bool success = kyouka1_nav_rl__srv__GetObservation_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
kyouka1_nav_rl__srv__GetObservation_Request__destroy(kyouka1_nav_rl__srv__GetObservation_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    kyouka1_nav_rl__srv__GetObservation_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__init(kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  kyouka1_nav_rl__srv__GetObservation_Request * data = NULL;

  if (size) {
    data = (kyouka1_nav_rl__srv__GetObservation_Request *)allocator.zero_allocate(size, sizeof(kyouka1_nav_rl__srv__GetObservation_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = kyouka1_nav_rl__srv__GetObservation_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        kyouka1_nav_rl__srv__GetObservation_Request__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__fini(kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      kyouka1_nav_rl__srv__GetObservation_Request__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

kyouka1_nav_rl__srv__GetObservation_Request__Sequence *
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array = (kyouka1_nav_rl__srv__GetObservation_Request__Sequence *)allocator.allocate(sizeof(kyouka1_nav_rl__srv__GetObservation_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = kyouka1_nav_rl__srv__GetObservation_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__destroy(kyouka1_nav_rl__srv__GetObservation_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    kyouka1_nav_rl__srv__GetObservation_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__are_equal(const kyouka1_nav_rl__srv__GetObservation_Request__Sequence * lhs, const kyouka1_nav_rl__srv__GetObservation_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!kyouka1_nav_rl__srv__GetObservation_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
kyouka1_nav_rl__srv__GetObservation_Request__Sequence__copy(
  const kyouka1_nav_rl__srv__GetObservation_Request__Sequence * input,
  kyouka1_nav_rl__srv__GetObservation_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(kyouka1_nav_rl__srv__GetObservation_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    kyouka1_nav_rl__srv__GetObservation_Request * data =
      (kyouka1_nav_rl__srv__GetObservation_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!kyouka1_nav_rl__srv__GetObservation_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          kyouka1_nav_rl__srv__GetObservation_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!kyouka1_nav_rl__srv__GetObservation_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `obs`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
kyouka1_nav_rl__srv__GetObservation_Response__init(kyouka1_nav_rl__srv__GetObservation_Response * msg)
{
  if (!msg) {
    return false;
  }
  // obs
  if (!rosidl_runtime_c__float__Sequence__init(&msg->obs, 0)) {
    kyouka1_nav_rl__srv__GetObservation_Response__fini(msg);
    return false;
  }
  // ok
  return true;
}

void
kyouka1_nav_rl__srv__GetObservation_Response__fini(kyouka1_nav_rl__srv__GetObservation_Response * msg)
{
  if (!msg) {
    return;
  }
  // obs
  rosidl_runtime_c__float__Sequence__fini(&msg->obs);
  // ok
}

bool
kyouka1_nav_rl__srv__GetObservation_Response__are_equal(const kyouka1_nav_rl__srv__GetObservation_Response * lhs, const kyouka1_nav_rl__srv__GetObservation_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // obs
  if (!rosidl_runtime_c__float__Sequence__are_equal(
      &(lhs->obs), &(rhs->obs)))
  {
    return false;
  }
  // ok
  if (lhs->ok != rhs->ok) {
    return false;
  }
  return true;
}

bool
kyouka1_nav_rl__srv__GetObservation_Response__copy(
  const kyouka1_nav_rl__srv__GetObservation_Response * input,
  kyouka1_nav_rl__srv__GetObservation_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // obs
  if (!rosidl_runtime_c__float__Sequence__copy(
      &(input->obs), &(output->obs)))
  {
    return false;
  }
  // ok
  output->ok = input->ok;
  return true;
}

kyouka1_nav_rl__srv__GetObservation_Response *
kyouka1_nav_rl__srv__GetObservation_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  kyouka1_nav_rl__srv__GetObservation_Response * msg = (kyouka1_nav_rl__srv__GetObservation_Response *)allocator.allocate(sizeof(kyouka1_nav_rl__srv__GetObservation_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(kyouka1_nav_rl__srv__GetObservation_Response));
  bool success = kyouka1_nav_rl__srv__GetObservation_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
kyouka1_nav_rl__srv__GetObservation_Response__destroy(kyouka1_nav_rl__srv__GetObservation_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    kyouka1_nav_rl__srv__GetObservation_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__init(kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  kyouka1_nav_rl__srv__GetObservation_Response * data = NULL;

  if (size) {
    data = (kyouka1_nav_rl__srv__GetObservation_Response *)allocator.zero_allocate(size, sizeof(kyouka1_nav_rl__srv__GetObservation_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = kyouka1_nav_rl__srv__GetObservation_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        kyouka1_nav_rl__srv__GetObservation_Response__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__fini(kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      kyouka1_nav_rl__srv__GetObservation_Response__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

kyouka1_nav_rl__srv__GetObservation_Response__Sequence *
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array = (kyouka1_nav_rl__srv__GetObservation_Response__Sequence *)allocator.allocate(sizeof(kyouka1_nav_rl__srv__GetObservation_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = kyouka1_nav_rl__srv__GetObservation_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__destroy(kyouka1_nav_rl__srv__GetObservation_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    kyouka1_nav_rl__srv__GetObservation_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__are_equal(const kyouka1_nav_rl__srv__GetObservation_Response__Sequence * lhs, const kyouka1_nav_rl__srv__GetObservation_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!kyouka1_nav_rl__srv__GetObservation_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
kyouka1_nav_rl__srv__GetObservation_Response__Sequence__copy(
  const kyouka1_nav_rl__srv__GetObservation_Response__Sequence * input,
  kyouka1_nav_rl__srv__GetObservation_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(kyouka1_nav_rl__srv__GetObservation_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    kyouka1_nav_rl__srv__GetObservation_Response * data =
      (kyouka1_nav_rl__srv__GetObservation_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!kyouka1_nav_rl__srv__GetObservation_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          kyouka1_nav_rl__srv__GetObservation_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!kyouka1_nav_rl__srv__GetObservation_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
