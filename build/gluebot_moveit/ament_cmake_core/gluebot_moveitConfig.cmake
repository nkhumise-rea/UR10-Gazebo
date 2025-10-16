# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_gluebot_moveit_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED gluebot_moveit_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(gluebot_moveit_FOUND FALSE)
  elseif(NOT gluebot_moveit_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(gluebot_moveit_FOUND FALSE)
  endif()
  return()
endif()
set(_gluebot_moveit_CONFIG_INCLUDED TRUE)

# output package information
if(NOT gluebot_moveit_FIND_QUIETLY)
  message(STATUS "Found gluebot_moveit: 0.0.0 (${gluebot_moveit_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'gluebot_moveit' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT gluebot_moveit_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(gluebot_moveit_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${gluebot_moveit_DIR}/${_extra}")
endforeach()
