cmake_minimum_required(VERSION 3.8)
project(stereo_camera)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -O2)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp          REQUIRED)
find_package(sensor_msgs     REQUIRED)
find_package(cv_bridge       REQUIRED)
find_package(image_transport REQUIRED)
find_package(OpenCV          REQUIRED)

add_executable(stereo_camera_node src/stereo_camera_node.cpp)

target_include_directories(stereo_camera_node PRIVATE ${OpenCV_INCLUDE_DIRS})

ament_target_dependencies(stereo_camera_node
  rclcpp
  sensor_msgs
  cv_bridge
  image_transport
)

target_link_libraries(stereo_camera_node ${OpenCV_LIBS})
install(TARGETS stereo_camera_node
  DESTINATION lib/${PROJECT_NAME}
)



#----------------------------------------------------------------
add_executable(stereo_cam_node src/stereo_cam_node.cpp)

target_include_directories(stereo_cam_node PRIVATE ${OpenCV_INCLUDE_DIRS})

ament_target_dependencies(stereo_cam_node
  rclcpp
  sensor_msgs
  cv_bridge
)

target_link_libraries(stereo_cam_node ${OpenCV_LIBS})

install(TARGETS stereo_cam_node
  DESTINATION lib/${PROJECT_NAME}
)


install(DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
#--------------------------------------------------------------



