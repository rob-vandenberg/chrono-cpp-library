# --- Version ------------------------------------------------------------
# ui-theme-editor/CMakeLists.txt 5.1.79

# --- Version history ----------------------------------------------------
# v5.1.79: The warnings of Microsoft's compiler on Windows
# v5.0.73: sample_program_pages
# v4.0.66: last_themes.cpp, the last dark and the last light theme (D-058)
# v4.0.62: The round button is CIconButton of the library now (D-054)
# v4.0.61: sample_menus.cpp, the open menus of the sample windows stay open (D-053)
# v4.0.55: editor_about.cpp, the About window of the editor (D-048)
# v4.0.53: The HSV numbers of the colours (hsv_colour, edited_theme, hsv_table_file) and theme_file_dialog.cpp
# v4.0.52: The dropdown after "follows" (follow_picker.cpp, colour_patch.cpp)
# v3.1.49: The sections and rows (role_layout.cpp); the sample About window (sample_about.cpp) with the licence text
# v3.1.43: The editor's own General page and the clickable code-name tooltip
# v3.1.41: The editor's own colour picker (colour_picker.cpp and its parts)
# v3.1.38: The sample message boxes that do not block (sample_message.cpp)
# v3.1.25: The 3-dot menu button of both sample windows (more_button.cpp)
# v3.1.20: The editor's own General settings (editor_general.cpp)
# v3.1.15: The round (i) button; on Wayland through Xwayland
# v3.1.14: Click to find, the first layout, the library's preview panel
# v3.1.13: Initial release: the UI Theme Editor and its test

# The parts are a library of their own, so the test checks the very windows the program shows.
add_library(chrono_ui_theme_editor_parts STATIC
    click_to_find.cpp
    colour_editor_window.cpp
    colour_names.cpp
    editor_about.cpp
    editor_general.cpp
    edited_theme.cpp
    element_roles.cpp
    last_themes.cpp
    more_button.cpp
    preview_panel.cpp
    qt_arguments.cpp
    qt_platform.cpp
    sample_main_window.cpp
    sample_about.cpp
    sample_menus.cpp
    sample_message.cpp
    sample_program_pages.cpp
    role_layout.cpp
    colour_patch.cpp
    colour_picker.cpp
    follow_picker.cpp
    hsv_colour.cpp
    hsv_table_file.cpp
    colour_grid.cpp
    custom_colours.cpp
    editor_general_section.cpp
    code_name_tip.cpp
    colour_field.cpp
    colour_preview.cpp
    colour_code_field.cpp
    screen_colour_picking.cpp
    sample_settings_window.cpp
    sample_tree.cpp
    theme_file_dialog.cpp
    window_layout.cpp)
# The licence text of the sample About window
qt_add_resources(chrono_ui_theme_editor_parts chrono_ui_theme_editor_license PREFIX "/ui-theme-editor" BASE ${PROJECT_SOURCE_DIR}
    FILES ${PROJECT_SOURCE_DIR}/LICENSE)
target_compile_options(chrono_ui_theme_editor_parts PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4,-Wall;-Wextra;-Wpedantic>")
target_compile_definitions(chrono_ui_theme_editor_parts PUBLIC UI_THEME_EDITOR_VERSION="${PROJECT_VERSION}")
target_include_directories(chrono_ui_theme_editor_parts PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(chrono_ui_theme_editor_parts PUBLIC chrono_cpp)

add_executable(chrono-ui-theme-editor main.cpp)
target_compile_options(chrono-ui-theme-editor PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4,-Wall;-Wextra;-Wpedantic>")
target_link_libraries(chrono-ui-theme-editor PRIVATE chrono_ui_theme_editor_parts)

find_package(Qt6 REQUIRED COMPONENTS Test)
add_executable(test_ui_theme_editor test_ui_theme_editor.cpp)
target_link_libraries(test_ui_theme_editor PRIVATE chrono_ui_theme_editor_parts Qt6::Test)
add_test(NAME test_ui_theme_editor COMMAND test_ui_theme_editor)
set_tests_properties(test_ui_theme_editor PROPERTIES TIMEOUT 60 ENVIRONMENT "QT_QPA_PLATFORM=offscreen:configfile=${CMAKE_CURRENT_SOURCE_DIR}/offscreen-screen.json")
