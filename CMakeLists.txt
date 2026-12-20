cmake_minimum_required(VERSION 3.21)
project(guikit_bundle VERSION 1.0.0 LANGUAGES CXX C)

if (PROJECT_IS_TOP_LEVEL)
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    if (NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    endif()

    if (MSVC)
        # Enable multi-processor translation-unit compilation across all bundle targets & submodules
        add_compile_options(/MP)
    endif()
endif()

option(GUIKIT_BUNDLE_BUILD_TEXT "Build standalone GuiKit glyph rasterizer & cache module (guikit::text)" ON)
option(GUIKIT_BUNDLE_BUILD_SDL "Build GuiKit SDL3 + ThorVG backend module (guikit::sdl)" ON)
option(GUIKIT_BUNDLE_BUILD_NATIVE "Build GuiKit Native platform + OpenGL ES3 backend module (guikit::native)" ON)
option(GUIKIT_BUNDLE_BUILD_SHOWROOM "Build full GuiKit Showroom interactive showcase (guikit_showroom / guikit_showroom_sdl)" ${PROJECT_IS_TOP_LEVEL})
option(GUIKIT_BUNDLE_BUILD_TESTS "Build and run unit tests for all GuiKit ecosystem repositories" ${PROJECT_IS_TOP_LEVEL})

if (DEFINED GUIKIT_BUNDLE_BUILD_DEMO)
    set(GUIKIT_BUNDLE_BUILD_SHOWROOM ${GUIKIT_BUNDLE_BUILD_DEMO})
endif()

if (GUIKIT_BUNDLE_BUILD_TESTS)
    enable_testing()
endif()

# Forward unified example/test switches into submodules via normal variables (CMP0077)
# so including guikit/bundle via add_subdirectory() never pollutes parent project cache.
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
if (ANDROID)
    set(GUIKIT_BUILD_EXAMPLES OFF)
    set(GUIKIT_SDL_BUILD_EXAMPLES OFF)
    set(GUIKIT_NATIVE_BUILD_EXAMPLES OFF)
else()
    set(GUIKIT_BUILD_EXAMPLES ${GUIKIT_BUNDLE_BUILD_SHOWROOM})
    set(GUIKIT_SDL_BUILD_EXAMPLES ${GUIKIT_BUNDLE_BUILD_SHOWROOM})
    set(GUIKIT_NATIVE_BUILD_EXAMPLES ${GUIKIT_BUNDLE_BUILD_SHOWROOM})
endif()
set(GUIKIT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_TEXT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_SDL_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_NATIVE_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_GEO_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_SIGNAL_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_COCKPIT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_DIAGRAM_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
set(GUIKIT_PLOT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})

add_subdirectory(guikit)
if (GUIKIT_BUNDLE_BUILD_TEXT AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/text/CMakeLists.txt")
    add_subdirectory(text)
endif()
if (GUIKIT_BUNDLE_BUILD_SDL AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/sdl/CMakeLists.txt")
    add_subdirectory(sdl)
endif()
if (GUIKIT_BUNDLE_BUILD_NATIVE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/native/CMakeLists.txt")
    add_subdirectory(native)
endif()
add_subdirectory(geo)
add_subdirectory(signal)
add_subdirectory(cockpit)
add_subdirectory(diagram)
add_subdirectory(plot)

# Umbrella target aggregating the entire GuiKit ecosystem
add_library(guikit_all INTERFACE)
add_library(guikit::all ALIAS guikit_all)
target_link_libraries(guikit_all INTERFACE
    guikit::guikit
    guikit::geo
    guikit::signal
    guikit::cockpit
    guikit::diagram
    guikit::plot
)
if (TARGET guikit::text)
    target_link_libraries(guikit_all INTERFACE guikit::text)
endif()
if (TARGET guikit::sdl)
    target_link_libraries(guikit_all INTERFACE guikit::sdl)
endif()
if (TARGET guikit::native)
    target_link_libraries(guikit_all INTERFACE guikit::native)
endif()

if (GUIKIT_BUNDLE_BUILD_SHOWROOM
    AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/showroom/CMakeLists.txt"
    AND (TARGET guikit::backend_sdl3 OR TARGET guikit::native))
    add_subdirectory(showroom)
endif()

if (GUIKIT_BUNDLE_BUILD_TESTS)
    add_test(
        NAME guikit_ecosystem_encapsulation_guard
        COMMAND ${CMAKE_COMMAND}
            "-DBUNDLE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/TestEcosystemEncapsulationGuard.cmake"
    )
endif()
