cmake_minimum_required(VERSION 3.20)

project(embedded-cpp-controller LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ECC_SANITIZE "Enable address and undefined behavior sanitizers" OFF)

set(CMAKE_CTEST_ARGUMENTS "-L;capstone;--output-on-failure" CACHE STRING
  "Arguments passed to ctest from the test target" FORCE)

include(CTest)
find_package(GTest REQUIRED)

include("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

add_library(ecc_core STATIC
  src/clock.cpp
  src/history.cpp
  src/sensor.cpp)
target_link_libraries(ecc_core PUBLIC ecc_flags)
target_include_directories(ecc_core PUBLIC "${CMAKE_SOURCE_DIR}/include")

add_executable(controller src/main.cpp src/controller.cpp)
target_link_libraries(controller PRIVATE ecc_core ecc_flags)
if(NOT ECC_SANITIZE)
  target_sources(controller PRIVATE src/trap_new.cpp)
endif()

add_executable(capstone_test tests/capstone_test.cpp src/controller.cpp)
target_link_libraries(capstone_test PRIVATE ecc_core ecc_flags GTest::gtest_main)
target_compile_definitions(capstone_test PRIVATE
  GTEST_HAS_EXCEPTIONS=0
  GTEST_HAS_RTTI=0)
add_test(NAME capstone_test COMMAND capstone_test)
set_tests_properties(capstone_test PROPERTIES LABELS capstone)

if(NOT ECC_SANITIZE)
  add_test(NAME smoke COMMAND "${CMAKE_SOURCE_DIR}/tests/smoke.sh")
  set_tests_properties(smoke PROPERTIES
    LABELS capstone
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}")
endif()

add_test(NAME no_heap COMMAND "${CMAKE_SOURCE_DIR}/tools/check_no_heap.sh")
set_tests_properties(no_heap PROPERTIES
  LABELS capstone
  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

function(ecc_add_stage)
  cmake_parse_arguments(ARG "SAN_TEST" "NAME" "APP;TEST;LIBS;EXTRA_LABELS" ${ARGN})

  add_executable(${ARG_NAME} ${ARG_APP})
  target_link_libraries(${ARG_NAME} PRIVATE ecc_flags ${ARG_LIBS})
  target_include_directories(${ARG_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/include")

  if(ARG_SAN_TEST AND NOT ECC_SANITIZE)
    return()
  endif()
  if(NOT ARG_TEST)
    return()
  endif()

  set(test_name "${ARG_NAME}_test")
  add_executable(${test_name} ${ARG_TEST})
  target_link_libraries(${test_name} PRIVATE ecc_flags ${ARG_LIBS} GTest::gtest_main)
  target_include_directories(${test_name} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/include")
  target_compile_definitions(${test_name} PRIVATE
    GTEST_HAS_EXCEPTIONS=0
    GTEST_HAS_RTTI=0)
  add_test(NAME ${test_name} COMMAND ${test_name})
  set(labels learner)
  if(ARG_EXTRA_LABELS)
    list(APPEND labels ${ARG_EXTRA_LABELS})
  endif()
  set_tests_properties(${test_name} PROPERTIES LABELS "${labels}")
endfunction()

file(GLOB stage_lists CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/stages/*/CMakeLists.txt")
foreach(stage_list ${stage_lists})
  get_filename_component(stage_dir "${stage_list}" DIRECTORY)
  add_subdirectory("${stage_dir}")
endforeach()
