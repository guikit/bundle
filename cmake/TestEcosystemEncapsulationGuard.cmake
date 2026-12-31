# Automated Ecosystem Encapsulation & Hashing Architecture Guard
# Enforces across all bundle modules (`guikit`, `text`, `sdl`, `native`, `geo`,
# `signal`, `cockpit`, `diagram`) and `showroom`:
#   1. Zero hardcoded FNV-1a magic numbers outside `keel/hash.h` (use `keel::hash_args` / `keel::hash_append` / `keel::fnv1a64*`).
#   2. Zero legacy `detail::Hash(Bytes|StringView|Int64|Val|Args)` helpers.
#   3. Zero `guikit::detail::` internal API leaks inside user-space `showroom/src/`.

if(NOT DEFINED BUNDLE_ROOT OR NOT EXISTS "${BUNDLE_ROOT}")
    message(FATAL_ERROR "BUNDLE_ROOT must point to the bundle root directory")
endif()

set(SCAN_DIRS
    "guikit/include"
    "guikit/src"
    "text/include"
    "text/src"
    "sw/include"
    "sw/src"
    "gl/include"
    "gl/src"
    "sdl/include"
    "sdl/src"
    "native/include"
    "native/src"
    "geo/include"
    "geo/src"
    "signal/include"
    "signal/src"
    "cockpit/include"
    "cockpit/src"
    "diagram/include"
    "diagram/src"
    "plot/include"
    "plot/src"
    "inspector/include"
    "inspector/src"
    "showroom/src"
)

set(GLOBAL_FORBIDDEN
    "14695981039346656037"
    "1099511628211"
    "0x[fF][fF]51[aA][fF][dD]7[eE][dD]558[cC][cC][dD]"
    "detail::Hash(Bytes|StringView|Int64|Val|Args)"
    "\\.shortcut[ \t]*=[ \t]*\""
    "ConsumeShortcut\\([^)]*,"
    "guikit/core/(types|sinks|input_types|keymap|drag_drop|text_document|text_buffer|rich_text|text_util|node|solver|damage_tracker|hit_test_tree|focus_manager|overlay_manager|state_store|debug_inspector|control|scrollbar|main_window|shell_controls|element|image_cache|pixel_grid|zone)\\.hpp"
    "guikit/style/tokens\\.hpp"
    "using[ \t]+(Align|Action|WidgetResponse|ButtonResponse|UiStyle|TextLines|BoxScope)[ \t]*="
    "(^|[^A-Za-z0-9_])(DpValue|GUIKIT_LIFETIME_POINTER|StringTagListSink|TagItemListSink|TreeFilterSink|FromIndexLike)([^A-Za-z0-9_]|$)"
    "\\.has_target\\("
    "Optional<[^>]*Sink>"
)

set(VIOLATIONS "")
set(SCANNED_COUNT 0)

foreach(rel_dir IN LISTS SCAN_DIRS)
    set(abs_dir "${BUNDLE_ROOT}/${rel_dir}")
    if(NOT EXISTS "${abs_dir}")
        continue()
    endif()
    file(GLOB_RECURSE files "${abs_dir}/*.hpp" "${abs_dir}/*.h" "${abs_dir}/*.cpp")
    foreach(file IN LISTS files)
        if(file MATCHES "/third_party/")
            continue()
        endif()
        math(EXPR SCANNED_COUNT "${SCANNED_COUNT} + 1")
        file(STRINGS "${file}" lines ENCODING UTF-8)
        set(line_num 0)
        set(is_showroom FALSE)
        if(rel_dir STREQUAL "showroom/src")
            set(is_showroom TRUE)
        endif()
        foreach(line IN LISTS lines)
            math(EXPR line_num "${line_num} + 1")
            if(line MATCHES "^[ \t]*//")
                continue()
            endif()
            foreach(pat IN LISTS GLOBAL_FORBIDDEN)
                if(line MATCHES "${pat}")
                    file(RELATIVE_PATH rel "${BUNDLE_ROOT}" "${file}")
                    string(APPEND VIOLATIONS "  ${rel}:${line_num}: matched '${pat}' -> ${line}\n")
                endif()
            endforeach()
            if(is_showroom AND line MATCHES "(^|[^A-Za-z0-9_])guikit::detail::")
                file(RELATIVE_PATH rel "${BUNDLE_ROOT}" "${file}")
                string(APPEND VIOLATIONS "  ${rel}:${line_num}: showroom must not access internal guikit::detail:: -> ${line}\n")
            endif()
            if(is_showroom AND line MATCHES "guikit/engine/")
                file(RELATIVE_PATH rel "${BUNDLE_ROOT}" "${file}")
                string(APPEND VIOLATIONS "  ${rel}:${line_num}: showroom must not include internal guikit/engine/* headers -> ${line}\n")
            endif()
            if(file MATCHES "\\.cpp$" AND line MATCHES "ConsumeShortcut\\(")
                file(RELATIVE_PATH rel "${BUNDLE_ROOT}" "${file}")
                if(NOT rel STREQUAL "guikit/src/guikit/context.cpp"
                   AND NOT rel STREQUAL "guikit/src/guikit/overlays/context_menu.cpp")
                    string(APPEND VIOLATIONS "  ${rel}:${line_num}: use KeyAction/Keymap instead of direct ConsumeShortcut -> ${line}\n")
                endif()
            endif()
        endforeach()
    endforeach()
endforeach()

if(SCANNED_COUNT LESS 100)
    message(FATAL_ERROR "Expected at least 100 source/header files in ecosystem scan, only scanned ${SCANNED_COUNT}")
endif()

if(NOT "${VIOLATIONS}" STREQUAL "")
    message(FATAL_ERROR
        "Ecosystem Encapsulation & Hashing Architecture Guard FAILED!\n"
        "${VIOLATIONS}"
    )
endif()

message(STATUS "GuiKit Ecosystem Encapsulation & Hashing Guard passed (${SCANNED_COUNT} files scanned, 0 violations).")
