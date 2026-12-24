# Licensed to Florent Guelfucci under one or more agreements.
# Florent Guelfucci licenses this file to you under the MIT license.
# See the LICENSE file in the project root for more information.

# Standalone project, it is deliberately not included by the main CMakeLists.txt so that
# nobody has to download the other JSON libraries just to use TinyJSON.
# You would normally use run_benchmarks.py rather than this file directly.
cmake_minimum_required(VERSION 3.28)

project(TinyJSONBenchmarks
  DESCRIPTION "TinyJSON benchmarks against other JSON libraries"
  LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# All the TinyJSON versions to build, a list of `version=directory`.
# The default is the current source code.
set(TINYJSON_VERSIONS "current=${CMAKE_CURRENT_SOURCE_DIR}/.." CACHE STRING
  "List of version=directory of the TinyJSON versions to benchmark")

# The versions are pinned so the results can be reproduced.
# The names and versions are also shown in the report, see LIBRARIES in run_benchmarks.py
include(FetchContent)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)

FetchContent_Declare(benchmark
  GIT_REPOSITORY https://github.com/google/benchmark.git
  GIT_TAG v1.10.0
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_Declare(nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_Declare(simdjson
  GIT_REPOSITORY https://github.com/simdjson/simdjson.git
  GIT_TAG v5.5.0
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_Declare(yyjson
  GIT_REPOSITORY https://github.com/ibireme/yyjson.git
  GIT_TAG 0.13.0
  GIT_SHALLOW TRUE
  SYSTEM)
# RapidJSON is header only, SOURCE_SUBDIR points to a directory that does not exist
# so that we only download the code and do not run its own (very old) CMakeLists.txt
FetchContent_Declare(rapidjson
  GIT_REPOSITORY https://github.com/Tencent/rapidjson.git
  GIT_TAG 297637bc0a0f00dc504dbc1a47ebdaa577f8ae19
  GIT_SUBMODULES ""
  SOURCE_SUBDIR do_not_configure)
FetchContent_MakeAvailable(benchmark nlohmann_json simdjson yyjson rapidjson)

# Add a benchmark executable, our own code is always built with warnings as errors.
function(add_json_benchmark target source)
  add_executable(${target} ${source} src/runner.h)
  target_link_libraries(${target} PRIVATE benchmark::benchmark)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /WX /utf-8)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Werror)
  endif()
  set_target_properties(${target} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin")
endfunction()

add_json_benchmark(bench_nlohmann src/adapter_nlohmann.cpp)
target_link_libraries(bench_nlohmann PRIVATE nlohmann_json::nlohmann_json)

add_json_benchmark(bench_simdjson src/adapter_simdjson.cpp)
target_link_libraries(bench_simdjson PRIVATE simdjson::simdjson)

add_json_benchmark(bench_yyjson src/adapter_yyjson.cpp)
target_link_libraries(bench_yyjson PRIVATE yyjson)

add_json_benchmark(bench_rapidjson src/adapter_rapidjson.cpp)
target_include_directories(bench_rapidjson SYSTEM PRIVATE "${rapidjson_SOURCE_DIR}/include")

# One library and one executable per TinyJSON version.
# The library itself does not use warnings as errors, older versions do have warnings.
foreach(entry IN LISTS TINYJSON_VERSIONS)
  string(REGEX MATCH "^([^=]+)=(.+)$" matched "${entry}")
  if(NOT matched)
    message(FATAL_ERROR "Invalid TINYJSON_VERSIONS entry, expected version=directory: ${entry}")
  endif()
  set(version "${CMAKE_MATCH_1}")
  set(directory "${CMAKE_MATCH_2}")
  add_library(tinyjson_${version} STATIC "${directory}/src/TinyJSON.cpp")
  target_include_directories(tinyjson_${version} SYSTEM PUBLIC "${directory}/src")
  add_json_benchmark(bench_tinyjson_${version} src/adapter_tinyjson.cpp)
  target_link_libraries(bench_tinyjson_${version} PRIVATE tinyjson_${version})
endforeach()
