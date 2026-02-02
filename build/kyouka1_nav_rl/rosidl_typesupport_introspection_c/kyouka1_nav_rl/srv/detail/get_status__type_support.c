// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from kyouka1_nav_rl:srv/GetStatus.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "kyouka1_nav_rl/srv/detail/get_status__rosidl_typesupport_introspection_c.h"
#include "kyouka1_nav_rl/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "kyouka1_nav_rl/srv/detail/get_status__functions.h"
#include "kyouka1_nav_rl/srv/detail/get_status__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  kyouka1_nav_rl__srv__GetStatus_Request__init(message_memory);
}

void kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_fini_function(void * message_memory)
{
  kyouka1_nav_rl__srv__GetStatus_Request__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_member_array[1] = {
  {
    "structure_needs_at_least_one_member",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Request, structure_needs_at_least_one_member),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_members = {
  "kyouka1_nav_rl__srv",  // message namespace
  "GetStatus_Request",  // message name
  1,  // number of fields
  sizeof(kyouka1_nav_rl__srv__GetStatus_Request),
  kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_member_array,  // message members
  kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_type_support_handle = {
  0,
  &kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_kyouka1_nav_rl
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus_Request)() {
  if (!kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_type_support_handle.typesupport_identifier) {
    kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &kyouka1_nav_rl__srv__GetStatus_Request__rosidl_typesupport_introspection_c__GetStatus_Request_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "kyouka1_nav_rl/srv/detail/get_status__rosidl_typesupport_introspection_c.h"
// already included above
// #include "kyouka1_nav_rl/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "kyouka1_nav_rl/srv/detail/get_status__functions.h"
// already included above
// #include "kyouka1_nav_rl/srv/detail/get_status__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  kyouka1_nav_rl__srv__GetStatus_Response__init(message_memory);
}

void kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_fini_function(void * message_memory)
{
  kyouka1_nav_rl__srv__GetStatus_Response__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_member_array[6] = {
  {
    "is_success",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Response, is_success),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_collision",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Response, is_collision),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_timeout",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Response, is_timeout),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "dg",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Response, dg),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "min_scan",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Response, min_scan),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "step",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(kyouka1_nav_rl__srv__GetStatus_Response, step),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_members = {
  "kyouka1_nav_rl__srv",  // message namespace
  "GetStatus_Response",  // message name
  6,  // number of fields
  sizeof(kyouka1_nav_rl__srv__GetStatus_Response),
  kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_member_array,  // message members
  kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_type_support_handle = {
  0,
  &kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_kyouka1_nav_rl
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus_Response)() {
  if (!kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_type_support_handle.typesupport_identifier) {
    kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &kyouka1_nav_rl__srv__GetStatus_Response__rosidl_typesupport_introspection_c__GetStatus_Response_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "kyouka1_nav_rl/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "kyouka1_nav_rl/srv/detail/get_status__rosidl_typesupport_introspection_c.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/service_introspection.h"

// this is intentionally not const to allow initialization later to prevent an initialization race
static rosidl_typesupport_introspection_c__ServiceMembers kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_members = {
  "kyouka1_nav_rl__srv",  // service namespace
  "GetStatus",  // service name
  // these two fields are initialized below on the first access
  NULL,  // request message
  // kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_Request_message_type_support_handle,
  NULL  // response message
  // kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_Response_message_type_support_handle
};

static rosidl_service_type_support_t kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_type_support_handle = {
  0,
  &kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_members,
  get_service_typesupport_handle_function,
};

// Forward declaration of request/response type support functions
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus_Request)();

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus_Response)();

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_kyouka1_nav_rl
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus)() {
  if (!kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_type_support_handle.typesupport_identifier) {
    kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  rosidl_typesupport_introspection_c__ServiceMembers * service_members =
    (rosidl_typesupport_introspection_c__ServiceMembers *)kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_type_support_handle.data;

  if (!service_members->request_members_) {
    service_members->request_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus_Request)()->data;
  }
  if (!service_members->response_members_) {
    service_members->response_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, kyouka1_nav_rl, srv, GetStatus_Response)()->data;
  }

  return &kyouka1_nav_rl__srv__detail__get_status__rosidl_typesupport_introspection_c__GetStatus_service_type_support_handle;
}
