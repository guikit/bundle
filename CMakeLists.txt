cmake_minimum_required(VERSION 3.21)
project(guikit_bundle VERSION 1.0.0 LANGUAGES CXX C)

if ((KEEL_BARE_FREESTANDING OR KEEL_FREESTANDING OR CMAKE_SYSTEM_NAME STREQUAL "Generic")
    AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|riscv64|loongarch64)$")
    enable_language(ASM)
endif()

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

set(_GUIKIT_BUNDLE_FREESTANDING OFF)
if (KEEL_FREESTANDING OR CMAKE_SYSTEM_NAME STREQUAL "Generic")
    set(_GUIKIT_BUNDLE_FREESTANDING ON)
endif()

option(GUIKIT_BUNDLE_BUILD_TEXT "Build standalone GuiKit glyph rasterizer & cache module (guikit::text)" ON)
option(GUIKIT_BUNDLE_BUILD_SW "Build GuiKit pure C++20 software canvas module (guikit::sw)" ON)
option(GUIKIT_BUNDLE_BUILD_GL "Build GuiKit OpenGL ES 3.0 hardware canvas module (guikit::gl)" ON)
option(GUIKIT_BUNDLE_BUILD_BARE "Build GuiKit bare-metal platform module (guikit::bare)" ON)
if (_GUIKIT_BUNDLE_FREESTANDING)
    option(GUIKIT_BUNDLE_BUILD_SDL "Build GuiKit SDL3 + ThorVG backend module (guikit::sdl)" OFF)
    option(GUIKIT_BUNDLE_BUILD_NATIVE "Build GuiKit Native platform + OpenGL ES3 backend module (guikit::native)" OFF)
else()
    option(GUIKIT_BUNDLE_BUILD_SDL "Build GuiKit SDL3 + ThorVG backend module (guikit::sdl)" ON)
    option(GUIKIT_BUNDLE_BUILD_NATIVE "Build GuiKit Native platform + OpenGL ES3 backend module (guikit::native)" ON)
endif()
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
if (ANDROID OR _GUIKIT_BUNDLE_FREESTANDING)
    set(GUIKIT_BUILD_EXAMPLES OFF)
    set(GUIKIT_SDL_BUILD_EXAMPLES OFF)
    set(GUIKIT_NATIVE_BUILD_EXAMPLES OFF)
else()
    set(GUIKIT_BUILD_EXAMPLES ${GUIKIT_BUNDLE_BUILD_SHOWROOM})
    set(GUIKIT_SDL_BUILD_EXAMPLES ${GUIKIT_BUNDLE_BUILD_SHOWROOM})
    set(GUIKIT_NATIVE_BUILD_EXAMPLES ${GUIKIT_BUNDLE_BUILD_SHOWROOM})
endif()
if (_GUIKIT_BUNDLE_FREESTANDING)
    set(GUIKIT_BUILD_TESTS OFF)
    set(GUIKIT_TEXT_BUILD_TESTS OFF)
    set(GUIKIT_SW_BUILD_TESTS OFF)
    set(GUIKIT_GL_BUILD_TESTS OFF)
    set(GUIKIT_BARE_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_SDL_BUILD_TESTS OFF)
    set(GUIKIT_NATIVE_BUILD_TESTS OFF)
    set(GUIKIT_GEO_BUILD_TESTS OFF)
    set(GUIKIT_SIGNAL_BUILD_TESTS OFF)
    set(GUIKIT_COCKPIT_BUILD_TESTS OFF)
    set(GUIKIT_DIAGRAM_BUILD_TESTS OFF)
    set(GUIKIT_PLOT_BUILD_TESTS OFF)
else()
    set(GUIKIT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_TEXT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_SW_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_GL_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_BARE_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_SDL_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_NATIVE_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_GEO_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_SIGNAL_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_COCKPIT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_DIAGRAM_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
    set(GUIKIT_PLOT_BUILD_TESTS ${GUIKIT_BUNDLE_BUILD_TESTS})
endif()

# In freestanding mode, load keelcpp/bare BEFORE guikit/text so freestanding keel::keel and keel::font aliases exist.
if (_GUIKIT_BUNDLE_FREESTANDING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/bare/third_party/bare/CMakeLists.txt" AND NOT TARGET keel::bare)
    set(KEEL_BARE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    add_subdirectory(bare/third_party/bare EXCLUDE_FROM_ALL)
endif()

add_subdirectory(guikit)
if (GUIKIT_BUNDLE_BUILD_TEXT AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/text/CMakeLists.txt")
    add_subdirectory(text)
endif()
if (GUIKIT_BUNDLE_BUILD_SW AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/sw/CMakeLists.txt")
    add_subdirectory(sw)
endif()
if (GUIKIT_BUNDLE_BUILD_GL AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gl/CMakeLists.txt")
    add_subdirectory(gl)
endif()
if (GUIKIT_BUNDLE_BUILD_BARE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/bare/CMakeLists.txt")
    add_subdirectory(bare)
endif()
if (GUIKIT_BUNDLE_BUILD_SDL AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/sdl/CMakeLists.txt")
    add_subdirectory(sdl)
endif()
if (GUIKIT_BUNDLE_BUILD_NATIVE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/native/CMakeLists.txt")
    add_subdirectory(native)
endif()
add_subdirectory(geo)
if (NOT TARGET guikit::signal)
    add_subdirectory(signal)
endif()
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
if (TARGET guikit::sw)
    target_link_libraries(guikit_all INTERFACE guikit::sw)
endif()
if (TARGET guikit::gl)
    target_link_libraries(guikit_all INTERFACE guikit::gl)
endif()
if (TARGET guikit::sdl)
    target_link_libraries(guikit_all INTERFACE guikit::sdl)
endif()
if (TARGET guikit::native)
    target_link_libraries(guikit_all INTERFACE guikit::native)
endif()

if (GUIKIT_BUNDLE_BUILD_SHOWROOM
    AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/showroom/CMakeLists.txt"
    AND (TARGET guikit::backend_sdl3 OR TARGET guikit::native OR (TARGET guikit::bare AND _GUIKIT_BUNDLE_FREESTANDING)))
    add_subdirectory(showroom)
endif()

if (TARGET keel::bare AND NOT _GUIKIT_BUNDLE_FREESTANDING AND NOT EMSCRIPTEN AND NOT ANDROID)
    add_library(guikit_usb_image_builder STATIC
        tools/usb_image_builder.cpp
    )
    target_compile_features(guikit_usb_image_builder PUBLIC cxx_std_20)
    target_include_directories(guikit_usb_image_builder PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/tools")
    target_link_libraries(guikit_usb_image_builder PUBLIC keel::bare keel::keel)
    if (COMMAND guikit_enforce_guidelines)
        guikit_enforce_guidelines(guikit_usb_image_builder)
    endif()

    add_executable(guikit_mkusb
        tools/guikit_mkusb.cpp
    )
    target_compile_features(guikit_mkusb PRIVATE cxx_std_20)
    target_link_libraries(guikit_mkusb PRIVATE guikit_usb_image_builder)
    if (COMMAND guikit_enforce_guidelines)
        guikit_enforce_guidelines(guikit_mkusb)
    endif()

    if (GUIKIT_BUNDLE_BUILD_TESTS)
        add_executable(test_mkusb
            tests/test_mkusb.cpp
        )
        target_compile_features(test_mkusb PRIVATE cxx_std_20)
        target_link_libraries(test_mkusb PRIVATE guikit_usb_image_builder)
        if (COMMAND guikit_enforce_guidelines)
            guikit_enforce_guidelines(test_mkusb)
        endif()
        add_test(NAME mkusb COMMAND test_mkusb)
    endif()
endif()

if (NOT _GUIKIT_BUNDLE_FREESTANDING AND NOT EMSCRIPTEN AND NOT ANDROID)
    add_library(guikit_remote_tcp_host STATIC
        tools/remote_tcp_host.cpp
    )
    target_compile_features(guikit_remote_tcp_host PUBLIC cxx_std_20)
    target_include_directories(guikit_remote_tcp_host PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/tools")
    target_link_libraries(guikit_remote_tcp_host PUBLIC guikit::core keel::keel keel::json)
    if (WIN32)
        target_link_libraries(guikit_remote_tcp_host PRIVATE ws2_32)
    endif()
    if (COMMAND guikit_enforce_guidelines)
        guikit_enforce_guidelines(guikit_remote_tcp_host
            HEADERS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/tools"
            ALLOWED_ANGLE_PREFIXES "winsock2.h;ws2tcpip.h;sys/;netinet/;arpa/;unistd.h;fcntl.h;poll.h"
        )
    endif()

    add_executable(guikit_ctl
        tools/guikit_ctl.cpp
    )
    target_compile_features(guikit_ctl PRIVATE cxx_std_20)
    target_link_libraries(guikit_ctl PRIVATE guikit_remote_tcp_host)
    if (COMMAND guikit_enforce_guidelines)
        guikit_enforce_guidelines(guikit_ctl)
    endif()

    if (GUIKIT_BUNDLE_BUILD_TESTS AND TARGET guikit::sw)
        add_executable(test_remote_ctl
            tests/test_remote_ctl.cpp
        )
        target_compile_features(test_remote_ctl PRIVATE cxx_std_20)
        target_link_libraries(test_remote_ctl PRIVATE guikit_remote_tcp_host guikit::sw)
        if (COMMAND guikit_enforce_guidelines)
            guikit_enforce_guidelines(test_remote_ctl)
        endif()
        add_test(NAME remote_ctl COMMAND test_remote_ctl)
    endif()
endif()

if (GUIKIT_BUNDLE_BUILD_TESTS AND NOT _GUIKIT_BUNDLE_FREESTANDING)
    add_test(
        NAME guikit_ecosystem_encapsulation_guard
        COMMAND ${CMAKE_COMMAND}
            "-DBUNDLE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/TestEcosystemEncapsulationGuard.cmake"
    )
endif()
