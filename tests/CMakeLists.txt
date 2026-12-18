# Licensed to Florent Guelfucci under one or more agreements.
# Florent Guelfucci licenses this file to you under the MIT license.
# See the LICENSE file in the project root for more information.
cmake_minimum_required (VERSION 3.28)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(Project TinyJSONTests)

include(GoogleTest)

project (${Project}
  VERSION 0.0.1
  DESCRIPTION "TinyJSON Tests"
  LANGUAGES CXX C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)

set( Headers
  "testshelper.h"
)

set( Sources
  "testjsonchecker.cpp"
  "testgenericget.cpp"
  "testdefaultget.cpp"
  "testtinyjson.cpp"
  "testtinyjsonarrays.cpp"
  "testtinyjsonbooleans.cpp"
  "testtinyjsondump.cpp"
  "testtinyjsonexceptions.cpp"
  "testtinyjsonexponents.cpp"
  "testtinyjsonis_numeric.cpp"
  "testtinyjsoniterators.cpp"
  "testtinyjsonnulls.cpp"
  "testtinyjsonnumbers.cpp"
  "testtinyjsonobjects.cpp"
  "testtinyjsonstrings.cpp"
  "testtinyjsonvaluesget.cpp"
  "testtinyjsonversion.cpp"
  "testtinyjsonwarnings.cpp"
  "testtinyjsonlinecolumn.cpp"
  "testtinyjsonconstructors.cpp"
  "testtinyjsonwrite.cpp"
  "testtinyjsonfloatprecision.cpp"
  "testtinyjsonset.cpp"
  "testtinyjsonoptional.cpp"
  "testduplicatekeys.cpp"
  "testjson5comments.cpp"
  "testjson5spec_comments.cpp"
  "testparse5.cpp"
  "testjson5strings.cpp"
  "testjson5arrays.cpp"
  "testjson5numbers.cpp"
  "testjson5objects.cpp"
  "testjson5misc.cpp"
  "testjson5newlines.cpp"
  "testtinyjsonperformance.cpp"
)
add_executable(
  ${Project}
  ${Headers}
  ${Sources}
)
target_link_libraries(${Project} PUBLIC gtest_main TinyJSON)

# Finds all the Google tests associated with the executable
gtest_discover_tests(${Project})

# The wide character tests, (TJ_USE_CHAR != 1).
# TJ_USE_CHAR changes the signature of every class so they need their own executable
# with their own copy of TinyJSON.cpp, they cannot be linked with the char build.
# char16_t is built here, the CI builds char8_t, char16_t and char32_t.
set(WideProject TinyJSONWideTests)
add_executable(
  ${WideProject}
  "testtinyjsonwidechar.cpp"
  "../src/TinyJSON.h"
  "../src/TinyJSON.cpp"
)
target_compile_definitions(${WideProject} PRIVATE TJ_USE_CHAR=16)
if(MSVC)
  target_compile_options(${WideProject} PRIVATE /W4 /WX)
else()
  target_compile_options(${WideProject} PRIVATE -Wall -Wextra -Werror)
endif()
target_link_libraries(${WideProject} PUBLIC gtest_main)
gtest_discover_tests(${WideProject} TEST_PREFIX "Wide16.")