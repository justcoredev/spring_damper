cmake_minimum_required(VERSION 3.24...3.30)

project(spring_damper VERSION 0.1.0 LANGUAGES C CXX)

include(FetchContent)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(RAYLIB_VERSION 6.0)
set(RAYGUI_VERSION 4.0)

FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
)

FetchContent_Declare(
    raygui
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raygui/archive/refs/tags/${RAYGUI_VERSION}.tar.gz
)

FetchContent_MakeAvailable(raylib)
FetchContent_MakeAvailable(raygui)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.h"
)

add_executable(spring_damper
    ${SOURCE_FILES}
    ${HEADER_FILES}
)

target_include_directories(spring_damper PRIVATE "${raygui_SOURCE_DIR}/src")
target_link_libraries(spring_damper PRIVATE raylib)