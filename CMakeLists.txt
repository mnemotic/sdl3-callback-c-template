cmake_minimum_required(VERSION 4.1 FATAL_ERROR)
project(sdl3-callback-c-template
    VERSION 0.1.0
    LANGUAGES C
)

if (MSVC)
    # This is the default for debug builds.
#    add_compile_options(/W4 "$<$<CONFIG:Debug>:/Od>")
else ()
    add_compile_options(-Wall -Wextra -Wpedantic "$<$<CONFIG:Debug>:-O0>")
endif ()

set(CMAKE_C_STANDARD 17)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(SDL3_mixer CONFIG REQUIRED)

add_subdirectory(src)
