# --- Version ------------------------------------------------------------
# tests/CMakeLists.txt 7.1.114

# --- Version history ----------------------------------------------------
# v7.1.114: test_window_place
# v7.1.113: test_shift_and_signs
# v7.1.103: One import and one export for every Chrono program
# v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
# v7.0.94: All tests run on Windows too
# v7.0.85: The window is called Preferences (D-079)
# v7.0.84: test_colours_in_code
# v7.0.83: The test of the UI Theme Editor stands here; the test screens named by what they are
# v6.0.82: test_title_bar, under a real KWin on X11 and Wayland
# v5.1.79: The warnings of Microsoft's compiler on Windows; test_window_blocker
# v5.1.76: test_update_steps in place of test_update_dialog
# v5.1.75: test_dialog_box and test_dialog_window
# v4.0.68: test_preview_panel on a screen of 1920 x 1080
# v4.0.64: test_icon_button once more without any font of the computer
# v4.0.62: test_icon_button
# v3.1.14: test_preview_panel
# v3.1.13: test_ui_theme_file: UI theme files saved and loaded
# v3.0.12: test_colour_table and test_window_colours: the colour table and per-window colours
# v2.2.11: test_larger_tick: the larger tick mark where its value's mark stands, at all 31 scales
# v2.2.10: test_row_heights: the rows of the Settings list at all 31 scales
# v2.2.9: test_translations: every text translated in each language
# v2.0.2: test_localization is test_regional_formats
# v1.1.1: The tests of the message box, About box, restart, pop-up placement, look and scaling, sections window and
#         keyboard shortcuts
# v1.1.0: The tests of the update check, the update window and Check for updates in General
# v1.0.0: Initial release: test_settings_window and test_localization, and the example program

find_package(Qt6 REQUIRED COMPONENTS Test)

# Each test runs offscreen, in 20 seconds at most.
function(chrono_cpp_test name)
    add_executable(${name} ${name}.cpp)
    target_compile_options(${name} PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4,-Wall;-Wextra;-Wpedantic>")
    target_link_libraries(${name} PRIVATE chrono_cpp Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES TIMEOUT 20 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endfunction()

chrono_cpp_test(test_settings_window)
chrono_cpp_test(test_regional_formats)
chrono_cpp_test(test_translations)
target_compile_definitions(test_translations PRIVATE CHRONO_CPP_LIBRARY_TRANSLATIONS_DIR="${PROJECT_SOURCE_DIR}/translations")
chrono_cpp_test(test_update_check)
chrono_cpp_test(test_update_steps)
chrono_cpp_test(test_general_updates)
chrono_cpp_test(test_message_box)
chrono_cpp_test(test_dialog_box)
chrono_cpp_test(test_dialog_window)
chrono_cpp_test(test_window_blocker)
chrono_cpp_test(test_about_box)
chrono_cpp_test(test_icon_button)
# Its symbols with the fonts of the library alone: an empty list of the computer's fonts.
if(NOT WIN32)  # Windows has no list of its fonts to leave empty
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/no-fonts.conf "<?xml version=\"1.0\"?>\n<!DOCTYPE fontconfig SYSTEM \"fonts.dtd\">\n<fontconfig/>\n")
    add_test(NAME test_icon_button_our_fonts COMMAND test_icon_button)
    set_tests_properties(test_icon_button_our_fonts PROPERTIES TIMEOUT 20 ENVIRONMENT
        "QT_QPA_PLATFORM=offscreen;CHRONO_ONLY_OUR_FONTS=1;FONTCONFIG_FILE=${CMAKE_CURRENT_BINARY_DIR}/no-fonts.conf")
endif()
chrono_cpp_test(test_program_restart)
chrono_cpp_test(test_popup_placement)
chrono_cpp_test(test_look)
chrono_cpp_test(test_contrast)
chrono_cpp_test(test_general_theme)
chrono_cpp_test(test_import_export)
chrono_cpp_test(test_colour_table)
chrono_cpp_test(test_ui_theme_file)
chrono_cpp_test(test_window_colours)
chrono_cpp_test(test_colours_in_code)
target_compile_definitions(test_colours_in_code PRIVATE SOURCE_FOLDER="${PROJECT_SOURCE_DIR}")
chrono_cpp_test(test_sections_window)
chrono_cpp_test(test_keyboard_shortcuts)
chrono_cpp_test(test_shift_and_signs)
# An offscreen screen of 1920 x 1080, so large scales are not clamped (cpp-application-requirements.md, 10.8 trap 19)
chrono_cpp_test(test_row_heights)
set_tests_properties(test_row_heights PROPERTIES ENVIRONMENT
    "QT_QPA_PLATFORM=offscreen:configfile=${CMAKE_CURRENT_SOURCE_DIR}/screen_1920x1080_with_title_bars.json")
chrono_cpp_test(test_larger_tick)
chrono_cpp_test(test_preview_panel)
# The same screen: a window that grows must have the room to.
set_tests_properties(test_preview_panel PROPERTIES ENVIRONMENT
    "QT_QPA_PLATFORM=offscreen:configfile=${CMAKE_CURRENT_SOURCE_DIR}/screen_1920x1080_with_title_bars.json")

# The UI Theme Editor
chrono_cpp_test(test_ui_theme_editor)
target_link_libraries(test_ui_theme_editor PRIVATE chrono_ui_theme_editor_parts)
set_tests_properties(test_ui_theme_editor PROPERTIES TIMEOUT 60 ENVIRONMENT
    "QT_QPA_PLATFORM=offscreen:configfile=${CMAKE_CURRENT_SOURCE_DIR}/screen_1920x1080_without_title_bars.json")

# The title bars under a real KWin on a closed screen of its own, on X11 and on Wayland; skipped where KWin isn't installed.
if(TARGET Qt6::DBus AND UNIX AND NOT APPLE)
    add_executable(test_title_bar test_title_bar.cpp window_manager.cpp window_manager.h)
    target_compile_options(test_title_bar PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(test_title_bar PRIVATE chrono_cpp Qt6::Test Qt6::DBus)
    foreach(kind x11 wayland)
        add_test(NAME test_title_bar_${kind} COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/under_kwin.sh ${kind} $<TARGET_FILE:test_title_bar>)
        set_tests_properties(test_title_bar_${kind} PROPERTIES TIMEOUT 60 SKIP_RETURN_CODE 77)
    endforeach()
    add_executable(test_window_place test_window_place.cpp)
    target_compile_options(test_window_place PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(test_window_place PRIVATE chrono_cpp Qt6::Test)
    add_test(NAME test_window_place_x11 COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/under_kwin.sh x11 $<TARGET_FILE:test_window_place>)
    set_tests_properties(test_window_place_x11 PROPERTIES TIMEOUT 60 SKIP_RETURN_CODE 77)
endif()

# On Windows the folders of the user follow from USERPROFILE and TMP: each test gets its own, so none writes in those of whoever runs it.
if(WIN32)
    file(COPY screen_1920x1080_with_title_bars.json screen_1920x1080_without_title_bars.json DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    get_property(all_tests DIRECTORY PROPERTY TESTS)
    foreach(test ${all_tests})
        # A colon in a file name ends it there, so the file with the screen is named from the build folder; and Qt has no fonts of its own there
        get_property(environment TEST ${test} PROPERTY ENVIRONMENT)
        string(REPLACE "configfile=${CMAKE_CURRENT_SOURCE_DIR}/" "configfile=" environment "${environment}")
        set(home "${CMAKE_BINARY_DIR}/test-home/${test}")
        file(MAKE_DIRECTORY "${home}/AppData/Local/Temp" "${home}/AppData/Roaming")
        set_property(TEST ${test} PROPERTY ENVIRONMENT "${environment}" "QT_QPA_FONTDIR=$ENV{SystemRoot}/Fonts" "USERPROFILE=${home}"
            "TMP=${home}/AppData/Local/Temp" "TEMP=${home}/AppData/Local/Temp")
        # Making a window takes several times as long there
        get_property(limit TEST ${test} PROPERTY TIMEOUT)
        math(EXPR limit "${limit} * 4")
        set_property(TEST ${test} PROPERTY TIMEOUT ${limit})
    endforeach()
endif()
