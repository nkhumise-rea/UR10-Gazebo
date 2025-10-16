cmake_minimum_required(VERSION 3.8)
project(squeeze_film)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(gz-sim8 REQUIRED)
find_package(gz-plugin3 REQUIRED COMPONENTS register)
set(GZ_PLUGIN_VER ${gz-plugin3_VERSION_MAJOR})

# Include headers 
include_directories(include)

# Create the plugin library
add_library(${PROJECT_NAME} SHARED
  src/squeeze_film_plugin.cc)

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 17)

# Link your plugin to Gazebo core libraries
# target_link_libraries(${PROJECT_NAME}
#   PRIVATE gz-plugin${GZ_PLUGIN_VER}::gz-plugin${GZ_PLUGIN_VER}
#   PRIVATE gz-sim9::gz-sim9)

target_link_libraries(${PROJECT_NAME}
  gz-plugin${GZ_PLUGIN_VER}::gz-plugin${GZ_PLUGIN_VER}
  gz-sim8::gz-sim8)

install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION lib)

install(DIRECTORY include/
  DESTINATION include)

ament_package()
