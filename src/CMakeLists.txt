include_directories(include)

add_executable(hello-sdl3
    main.c
)

set_target_properties(hello-sdl3 PROPERTIES
    # Build as console app for debugging.
    WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>
)

target_sources(hello-sdl3
    PRIVATE
    main.c
)

target_link_libraries(hello-sdl3
    PRIVATE SDL3::SDL3
    PRIVATE SDL3_ttf::SDL3_ttf
    PRIVATE SDL3_image::SDL3_image
    PRIVATE SDL3_mixer::SDL3_mixer
)
