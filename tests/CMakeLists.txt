cmake_minimum_required(VERSION 3.21)

project(
  topgg_tests
  LANGUAGES CXX
  HOMEPAGE_URL "https://docs.top.gg/docs"
  DESCRIPTION "Top.gg C++ SDK's unit tests."
)

set(TOPGG_BASE_URL "" CACHE STRING "The Top.gg API base URL to use" FORCE)
set(TOPGG_TEST ON CACHE BOOL "Enable this in case of unit test integration" FORCE)

if("${TOPGG_BASE_URL}" STREQUAL "")
set(TOPGG_BASE_URL "https://top.gg/api/v1")
endif()

string(REGEX REPLACE "^https?:\/\/top\.gg" "" TOPGG_BASE_URL_SUFFIX "${TOPGG_BASE_URL}")
set(TOPGG_BASE_URL "https://localhost:3000${TOPGG_BASE_URL_SUFFIX}")

add_subdirectory(.. topgg)

execute_process(
  COMMAND openssl req -x509 -newkey rsa:4096
          -keyout "${CMAKE_CURRENT_LIST_DIR}/key.pem"
          -out "${CMAKE_CURRENT_LIST_DIR}/cert.pem"
          -sha256 -days 365 -nodes -subj "/CN=localhost"
  WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
)

file(READ "${CMAKE_CURRENT_LIST_DIR}/cert.pem" TOPGG_TEST_CERT_PEM_CONTENT)
file(READ "${CMAKE_CURRENT_LIST_DIR}/key.pem" TOPGG_TEST_KEY_PEM_CONTENT)

configure_file(
  "${CMAKE_CURRENT_LIST_DIR}/include/topgg_tests/certs.h.in"
  "${CMAKE_CURRENT_LIST_DIR}/include/topgg_tests/certs.h"
  @ONLY
)

file(REMOVE "${CMAKE_CURRENT_LIST_DIR}/cert.pem")
file(REMOVE "${CMAKE_CURRENT_LIST_DIR}/key.pem")

file(GLOB TOPGG_MOCK_FILES ${CMAKE_CURRENT_LIST_DIR}/mocks/*.json)

set(TOPGG_EMBEDDED_MOCK_VARIABLES "")

foreach(TOPGG_MOCK_FILE ${TOPGG_MOCK_FILES})
file(READ ${TOPGG_MOCK_FILE} TOPGG_MOCK_CONTENT)

cmake_path(GET TOPGG_MOCK_FILE STEM TOPGG_MOCK_PROPERTY)

string(TOUPPER "${TOPGG_MOCK_PROPERTY}" TOPGG_MOCK_PROPERTY)
string(APPEND TOPGG_EMBEDDED_MOCK_VARIABLES "\n  constexpr const char MOCK_${TOPGG_MOCK_PROPERTY}[]{R\"(${TOPGG_MOCK_CONTENT})\"};")
endforeach()

configure_file(
  "${CMAKE_CURRENT_LIST_DIR}/include/topgg_tests/mocks.h.in"
  "${CMAKE_CURRENT_LIST_DIR}/include/topgg_tests/mocks.h"
  @ONLY
)

file(GLOB TOPGG_TEST_SOURCE_FILES ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp)
add_executable(topgg_tests ${TOPGG_TEST_SOURCE_FILES})

set_target_properties(topgg_tests PROPERTIES
  OUTPUT_NAME           topgg_tests
  CXX_STANDARD          17
  CXX_STANDARD_REQUIRED ON
)

if(MSVC)
target_compile_options(topgg_tests PRIVATE /EHsc /permissive- $<$<CONFIG:Debug>:/diagnostics:caret /MDd> $<$<CONFIG:Release>:/MD /O2 /Oi /Oy /Gy>)
else()
target_compile_options(topgg_tests PRIVATE $<$<CONFIG:Release>:-O3> -Wall -Wextra -Wpedantic -Wformat=2 -Wnull-dereference -Wuninitialized -Wdeprecated)
endif()

if(MSVC)
target_compile_definitions(topgg_tests PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

target_compile_definitions(topgg_tests PRIVATE TOPGG_BASE_URL_SUFFIX="${TOPGG_BASE_URL_SUFFIX}")

find_library(OPENSSL_LIBRARY REQUIRED NAMES ssl)
find_library(CRYPTO_LIBRARY REQUIRED NAMES crypto)
find_package(CURL REQUIRED)
find_package(GTest REQUIRED)

target_include_directories(topgg_tests PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include ${CMAKE_CURRENT_LIST_DIR}/../include ${GTEST_INCLUDE_DIR})
target_link_libraries(topgg_tests PRIVATE topgg CURL::libcurl ${OPENSSL_LIBRARY} ${CRYPTO_LIBRARY} GTest::gtest GTest::gtest_main)

add_custom_command(TARGET topgg_tests POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:topgg_tests> $<TARGET_FILE_DIR:topgg_tests>
  COMMAND_EXPAND_LISTS
)