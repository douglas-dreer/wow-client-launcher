cmake_minimum_required(VERSION 3.16)
project(wow_client_launcher VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_library(launcher_core
  src/realmlist.cpp
)
target_include_directories(launcher_core PUBLIC include)

if(MSVC)
  target_compile_options(launcher_core PRIVATE /W4)
else()
  target_compile_options(launcher_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(launcher src/main.cpp)
target_link_libraries(launcher PRIVATE launcher_core)

include(CTest)
if(BUILD_TESTING)
  add_executable(launcher_tests tests/test_realmlist.cpp)
  target_link_libraries(launcher_tests PRIVATE launcher_core)
  add_test(NAME realmlist COMMAND launcher_tests)
endif()
