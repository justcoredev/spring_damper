cmake_minimum_required(VERSION 3.24...3.30)

project(spring_damper VERSION 0.1.0 LANGUAGES C CXX)

if(EMSCRIPTEN)
    set(PLATFORM "Web" CACHE STRING "raylib target platform" FORCE)
endif()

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

target_include_directories(spring_damper PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    "${raygui_SOURCE_DIR}/src"
)
target_link_libraries(spring_damper PRIVATE raylib)

if(EMSCRIPTEN)
    set_target_properties(spring_damper PROPERTIES SUFFIX ".html")
    target_link_options(spring_damper PRIVATE
        "-sASYNCIFY"
        "-sALLOW_MEMORY_GROWTH=1"
        "--shell-file=${CMAKE_SOURCE_DIR}/docs/shell.html"
    )
    add_custom_command(TARGET spring_damper POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:spring_damper>"
            "${CMAKE_SOURCE_DIR}/docs/index.html"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE_DIR:spring_damper>/spring_damper.js"
            "${CMAKE_SOURCE_DIR}/docs/spring_damper.js"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE_DIR:spring_damper>/spring_damper.wasm"
            "${CMAKE_SOURCE_DIR}/docs/spring_damper.wasm"
    )
endif()