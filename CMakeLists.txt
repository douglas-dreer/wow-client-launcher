cmake_minimum_required(VERSION 3.16)
project(wow_client_launcher VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

configure_file(cmake/version.hpp.in ${CMAKE_BINARY_DIR}/generated/launcher/version.hpp @ONLY)

add_library(launcher_core
  src/realmlist.cpp
  src/client_locator.cpp
  src/config_wtf.cpp
)
target_include_directories(launcher_core PUBLIC include ${CMAKE_BINARY_DIR}/generated)

if(MSVC)
  target_compile_options(launcher_core PRIVATE /W4)
else()
  target_compile_options(launcher_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(launcher src/main.cpp)
target_link_libraries(launcher PRIVATE launcher_core)

include(CTest)
if(BUILD_TESTING)
  add_executable(launcher_tests_realmlist tests/test_realmlist.cpp)
  target_link_libraries(launcher_tests_realmlist PRIVATE launcher_core)
  add_test(NAME realmlist COMMAND launcher_tests_realmlist)

  add_executable(launcher_tests_config tests/test_config_wtf.cpp)
  target_link_libraries(launcher_tests_config PRIVATE launcher_core)
  add_test(NAME config_wtf COMMAND launcher_tests_config)

  add_executable(launcher_tests_locator tests/test_client_locator.cpp)
  target_link_libraries(launcher_tests_locator PRIVATE launcher_core)
  add_test(NAME client_locator COMMAND launcher_tests_locator)
endif()
