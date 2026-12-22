cmake_minimum_required(VERSION 3.20)
project(certeza VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(certeza_core src/interval.cpp)
target_include_directories(certeza_core PUBLIC include)

# Las garantias dependen de que el compilador respete IEEE 754.
# No activar nunca -ffast-math ni /fp:fast.
if(MSVC)
  target_compile_options(certeza_core PUBLIC /W4 /utf-8 /fp:precise)
else()
  target_compile_options(certeza_core PUBLIC -Wall -Wextra -Wpedantic -ffp-contract=off)
endif()

add_executable(certeza src/main.cpp)
target_link_libraries(certeza PRIVATE certeza_core)

include(CTest)
if(BUILD_TESTING)
  add_executable(interval_tests tests/interval_tests.cpp)
  target_link_libraries(interval_tests PRIVATE certeza_core)
  add_test(NAME interval_tests COMMAND interval_tests)
endif()
