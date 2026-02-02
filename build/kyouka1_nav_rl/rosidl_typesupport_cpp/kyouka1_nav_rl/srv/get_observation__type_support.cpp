// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from kyouka1_nav_rl:srv/GetObservation.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "kyouka1_nav_rl/srv/detail/get_observation__struct.hpp"
#include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace kyouka1_nav_rl
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _GetObservation_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _GetObservation_Request_type_support_ids_t;

static const _GetObservation_Request_type_support_ids_t _GetObservation_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _GetObservation_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _GetObservation_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _GetObservation_Request_type_support_symbol_names_t _GetObservation_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, kyouka1_nav_rl, srv, GetObservation_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, kyouka1_nav_rl, srv, GetObservation_Request)),
  }
};

typedef struct _GetObservation_Request_type_support_data_t
{
  void * data[2];
} _GetObservation_Request_type_support_data_t;

static _GetObservation_Request_type_support_data_t _GetObservation_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _GetObservation_Request_message_typesupport_map = {
  2,
  "kyouka1_nav_rl",
  &_GetObservation_Request_message_typesupport_ids.typesupport_identifier[0],
  &_GetObservation_Request_message_typesupport_symbol_names.symbol_name[0],
  &_GetObservation_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t GetObservation_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_GetObservation_Request_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<kyouka1_nav_rl::srv::GetObservation_Request>()
{
  return &::kyouka1_nav_rl::srv::rosidl_typesupport_cpp::GetObservation_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, kyouka1_nav_rl, srv, GetObservation_Request)() {
  return get_message_type_support_handle<kyouka1_nav_rl::srv::GetObservation_Request>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "kyouka1_nav_rl/srv/detail/get_observation__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace kyouka1_nav_rl
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _GetObservation_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _GetObservation_Response_type_support_ids_t;

static const _GetObservation_Response_type_support_ids_t _GetObservation_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _GetObservation_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _GetObservation_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _GetObservation_Response_type_support_symbol_names_t _GetObservation_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, kyouka1_nav_rl, srv, GetObservation_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, kyouka1_nav_rl, srv, GetObservation_Response)),
  }
};

typedef struct _GetObservation_Response_type_support_data_t
{
  void * data[2];
} _GetObservation_Response_type_support_data_t;

static _GetObservation_Response_type_support_data_t _GetObservation_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _GetObservation_Response_message_typesupport_map = {
  2,
  "kyouka1_nav_rl",
  &_GetObservation_Response_message_typesupport_ids.typesupport_identifier[0],
  &_GetObservation_Response_message_typesupport_symbol_names.symbol_name[0],
  &_GetObservation_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t GetObservation_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_GetObservation_Response_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<kyouka1_nav_rl::srv::GetObservation_Response>()
{
  return &::kyouka1_nav_rl::srv::rosidl_typesupport_cpp::GetObservation_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, kyouka1_nav_rl, srv, GetObservation_Response)() {
  return get_message_type_support_handle<kyouka1_nav_rl::srv::GetObservation_Response>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "kyouka1_nav_rl/srv/detail/get_observation__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/service_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace kyouka1_nav_rl
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _GetObservation_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _GetObservation_type_support_ids_t;

static const _GetObservation_type_support_ids_t _GetObservation_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _GetObservation_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _GetObservation_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _GetObservation_type_support_symbol_names_t _GetObservation_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, kyouka1_nav_rl, srv, GetObservation)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, kyouka1_nav_rl, srv, GetObservation)),
  }
};

typedef struct _GetObservation_type_support_data_t
{
  void * data[2];
} _GetObservation_type_support_data_t;

static _GetObservation_type_support_data_t _GetObservation_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _GetObservation_service_typesupport_map = {
  2,
  "kyouka1_nav_rl",
  &_GetObservation_service_typesupport_ids.typesupport_identifier[0],
  &_GetObservation_service_typesupport_symbol_names.symbol_name[0],
  &_GetObservation_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t GetObservation_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_GetObservation_service_typesupport_map),
  ::rosidl_typesupport_cpp::get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace kyouka1_nav_rl

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
get_service_type_support_handle<kyouka1_nav_rl::srv::GetObservation>()
{
  return &::kyouka1_nav_rl::srv::rosidl_typesupport_cpp::GetObservation_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, kyouka1_nav_rl, srv, GetObservation)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<kyouka1_nav_rl::srv::GetObservation>();
}

#ifdef __cplusplus
}
#endif
