
cmake_minimum_required(VERSION 3.20)

project(Mp3Player LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(SQLite3 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(TAGLIB REQUIRED IMPORTED_TARGET taglib)

# Collect source files, excluding the build directory
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/functions/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/colors/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/widgets/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/cppFunctions/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/configurableWidgets/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/windows/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/functions/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/colors/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/widgets/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/configurableWidgets/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/cppFunctions/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/windows/*.h"
)

add_executable(app
  ${SOURCES}
  ${HEADERS}
)

target_include_directories(app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(app PRIVATE
  Qt6::Widgets
  SQLite3::SQLite3
  PkgConfig::TAGLIB
)

target_compile_options(app PRIVATE
  -Wall
  -Wextra
)