cmake_minimum_required(VERSION 3.8)
project(grasp_fix_plugin)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(gz-sim9 REQUIRED)
find_package(gz-transport14 REQUIRED)
find_package(gz-msgs11 REQUIRED)
find_package(gz-common6 REQUIRED)

# Include headers 
include_directories(include)

# Create the plugin library
add_library(${PROJECT_NAME} SHARED 
  src/grasp_fix_plugin.cc)

# Link your plugin to Gazebo core libraries
target_link_libraries(${PROJECT_NAME}
  gz-sim9::gz-sim9
  gz-msgs11::gz-msgs11
  gz-transport14::gz-transport14
  gz-common6::gz-common6)

install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION lib)

install(DIRECTORY include/
  DESTINATION include)

ament_package()
