cmake_minimum_required(VERSION 3.20)
project(my_cpp_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)

add_executable(cpp_node src/my_first_node.cpp)
target_link_libraries(cpp_node
  PRIVATE
  rclcpp::rclcpp
)

add_executable(robot_news_station src/robot_news_station.cpp)
target_link_libraries(robot_news_station
  PRIVATE
  rclcpp::rclcpp 
  example_interfaces::example_interfaces
)

add_executable(smartphone src/smartphone.cpp)
target_link_libraries(smartphone
  PRIVATE
  rclcpp::rclcpp 
  example_interfaces::example_interfaces
)

add_executable(number_publisher src/number_publisher_station.cpp)
target_link_libraries(number_publisher
  PRIVATE
  rclcpp::rclcpp 
  example_interfaces::example_interfaces
)

add_executable(number_subscriber_publish src/number_subscriber_publish.cpp)
target_link_libraries(number_subscriber_publish
  PRIVATE
  rclcpp::rclcpp 
  example_interfaces::example_interfaces
)

add_executable(add_two_ints_server src/add_two_ints_server.cpp)
target_link_libraries(add_two_ints_server
  PRIVATE
  rclcpp::rclcpp 
  example_interfaces::example_interfaces
)

add_executable(add_two_ints_client_no_oop src/add_two_ints_client_no_oop.cpp)
target_link_libraries(add_two_ints_client_no_oop
  PRIVATE
  rclcpp::rclcpp 
  example_interfaces::example_interfaces
)



install(TARGETS 
  cpp_node
  robot_news_station
  smartphone
  number_publisher
  number_subscriber_publish
  add_two_ints_server
  add_two_ints_client_no_oop
  DESTINATION lib/${PROJECT_NAME}

)


ament_package()
