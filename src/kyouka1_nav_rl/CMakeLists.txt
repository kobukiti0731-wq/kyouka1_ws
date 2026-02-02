cmake_minimum_required(VERSION 3.5)
project(kyouka1_nav_rl)

if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

find_package(ament_cmake REQUIRED)
find_package(ament_cmake_python REQUIRED)
find_package(rclpy REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(gazebo_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

set(srv_files
  "srv/GetObservation.srv"
  "srv/ResetEpisode.srv"
  "srv/GetStatus.srv"
)

rosidl_generate_interfaces(${PROJECT_NAME}
  ${srv_files}
  DEPENDENCIES builtin_interfaces std_msgs
)


file(GLOB PY_MODULES "${CMAKE_CURRENT_LIST_DIR}/kyouka1_nav_rl/*.py")
list(FILTER PY_MODULES EXCLUDE REGEX "__init__\\.py$")
add_custom_target(copy_python_sources ALL
  COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_py/${PROJECT_NAME}
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${PY_MODULES} ${CMAKE_CURRENT_BINARY_DIR}/rosidl_generator_py/${PROJECT_NAME}
)
add_dependencies(copy_python_sources ${PROJECT_NAME}__py)

if(NOT TARGET ament_cmake_python_symlink_${PROJECT_NAME} AND NOT TARGET ament_cmake_python_copy_${PROJECT_NAME})
  ament_python_install_package(${PROJECT_NAME})
endif()

install(PROGRAMS
  scripts/env_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch worlds models config
  DESTINATION share/${PROJECT_NAME}
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()
