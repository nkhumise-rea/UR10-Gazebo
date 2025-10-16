# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_squeeze_film_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED squeeze_film_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(squeeze_film_FOUND FALSE)
  elseif(NOT squeeze_film_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(squeeze_film_FOUND FALSE)
  endif()
  return()
endif()
set(_squeeze_film_CONFIG_INCLUDED TRUE)

# output package information
if(NOT squeeze_film_FIND_QUIETLY)
  message(STATUS "Found squeeze_film: 0.0.0 (${squeeze_film_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'squeeze_film' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT squeeze_film_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(squeeze_film_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${squeeze_film_DIR}/${_extra}")
endforeach()
