cmake_minimum_required(VERSION 3.16)
project(chrono-cpp-library VERSION 7.1.114 LANGUAGES CXX)

# --- Version ------------------------------------------------------------
# CMakeLists.txt 7.1.114
# --- Version history ----------------------------------------------------
# v7.1.114: The place of a window on a busy computer, and French digits
# v7.1.113: c_keyboard_layout.cpp, with the private headers of Qt's Gui module
# v7.1.112: The languages that the user defines are a part of the import and the export (D-094)
# v7.1.111: The windows for files are called "Import from..." and "Export to..." (D-093)
# v7.1.110: The import dialog names the program that shortcuts are of (D-092)
# v7.1.109: Shortcut files that come with a program (D-091)
# v7.1.108: The smallest size of Preferences and Keyboard Shortcuts is the one the program asks for
# v7.1.107: The title bar of the import dialog names the file
# v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
# v7.1.105: Activate theme after import, from the File menu
# v7.1.104: Preview in the import from the File menu
# v7.1.103: One import and one export for every Chrono program
# v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
# v7.1.101: Only the version
# v7.1.100: Only the version
# v7.1.99: A window for a file keeps its size and place with keepPlaceOfDialog()
# v7.1.98: Only the version
# v7.1.97: Version 7.1.97
# v7.0.96: src/chrono/dialog: file_name
# v7.0.95: The list of sections is at least 180 wide
# v7.0.94: All tests run on Windows too
# v7.0.93: Only the version
# v7.0.92: Only the version
# v7.0.91: Only the version
# v7.0.90: Only the version
# v7.0.89: Only the version
# v7.0.88: Only the version
# v7.0.87: Only the version
# v7.0.86: Cancel has its icon while an update is installed
# v7.0.85: The window Preferences; messages above the buttons (D-079, D-080)
# v7.0.84: The colours of applications from their own UI theme files (D-077)
# v7.0.83: src/ui-themes, src/chrono/drag_and_drop, window_centring (D-076)
# v6.0.82: CPreferencesWindow, the width and the titles of the dialog boxes, the buttons of the title bars; test_title_bar
# v5.1.81: The documents brought up to date; no code changed
# v5.1.80: src/chrono/dialog: c_save_file_dialog
# v5.1.79: The warnings of Microsoft's compiler on Windows; src/chrono/dialog: c_window_blocker, c_wrapped_label and drop_answer
# v5.1.78: A button's letter works without Alt only in a box without a part of its own
# v5.1.77: File > Load built-in theme in the UI Theme Editor
# v5.1.76: CUpdateSteps in place of CUpdateDialog
# v5.1.75: CDialog, CDialogBox and CDialogWindow; CKeyDialog, CReassignQuestion and FixedDialog go
# v5.0.74: In the built-in dark theme the list of sections follows Subdued in place of Background
# v5.0.73: The UI Theme Editor: a section for each kind of part; a divider in the list of a sections window; three more sample settings pages
# v5.0.72: New built-in UI themes; older UI theme files keep their look; text boxes of several lines have the border of fields
# v4.0.71: Seven shades, without Prominent; text boxes of several lines have the background of fields
# v4.0.70: A number box and an editable dropdown are wholly in the field background, their text part included
# v4.0.69: The eight shades Shadow, Secluded, Subdued, Background, Neutral, Featured, Prominent and Highlight; older UI theme files keep their look
# v4.0.68: The sample main window keeps its width too; a Settings window closed on a page with an open preview panel no longer grows
# v4.0.67: The base colour Success; five colour buttons in the UI Theme Editor, whose sample Settings window keeps its width
# v4.0.66: The UI Theme Editor opens the last dark and the last light theme by itself
# v4.0.65: The UI Theme Editor: a button About box, and the names of unticked rows in Text muted
# v4.0.64: The symbols of an Icon button come from the library's own Noto Sans
# v4.0.63: The icons follow the background they stand on, in the colours of their own window
# v4.0.62: CIconButton, with nine colours of the UI theme; the five Icon buttons of the UI Theme Editor
# v4.0.61: The open menus and dropdown lists of the sample windows stay open while the editor is used
# v4.0.60: The start script of the UI Theme Editor only starts it, and never builds
# v4.0.59: The usual margins of the group boxes in the UI Theme Editor
# v4.0.58: "Sample text" before the colours in the UI Theme Editor
# v4.0.57: The rows of the UI Theme Editor on two lines, so that its window can be narrow
# v4.0.56: The UI Theme Editor has buttons for its two sample windows
# v4.0.55: The UI Theme Editor has Help > About..., with F1; its line Color space above the file name
# v4.0.54: The UI Theme Editor has a menu bar; its windows and those of Import and Export remember their place
# v4.0.53: The UI Theme Editor keeps the Hue, Sat and Val entered for a colour, also in the theme file
# v4.0.52: Every theme has its own links from the roles to the base colours, chosen in the UI Theme Editor
# v4.0.51: Seven shades and three gradients among the base colours; Surface, Background and Raised are renamed
# v3.1.50: UI theme files are saved as JSON, and read as JSON, XML and the older .ini
# v3.1.49: Group title, the pressed and disabled colours of a button; the UI Theme Editor: a box per element, About
# v3.1.48: Text colours of their own for the menu bar, and for menus and dropdown lists
# v3.1.47: Rows and disabled colours of their own for the parts of a slider
# v3.1.46: A tick box and a radio button have colours per state; the base colour Line, strong
# v3.1.45: Flat grey rows; the header has its own text colour and alternate colours for a part that is switched on
# v3.1.44: The text of fields and the text of lists have separate colours
# v3.1.43: The UI Theme Editor names its file and can hide the code names and "follows …"
# v3.1.42: A table row in the sample windows is a row
# v3.1.41: The UI Theme Editor has its own colour picker
# v3.1.40: The tree of the sample main window is a fixed showcase
# v3.1.39: One click shows all the colours of a row, a tab or a menu bar item
# v3.1.38: The disabled border of disabled buttons and dropdowns; sample message boxes that do not block
# v3.1.37: A busy progress bar drawn by us, its block moving; busy_progress.cpp
# v3.1.36: The Clicked item view names the element; a progress bar click shows all its colours
# v3.1.35: Six separate backgrounds; the menu bar, menus and progress bar flat; Reset Defaults, Undo and Redo,
#          the Clicked item view and Ctrl+A in the UI Theme Editor; role_background.cpp
# v3.1.34: In row mode a tree shows its focus on the whole row: a click repaints the whole old and new row at once
# v3.1.33: Every list is in row mode or cell mode: in row mode the whole row has one state, in cell mode each cell
# v3.1.32: Toolbar, tabs and menus flat in their own colours; disabled icons in the disabled text colour;
#          a row is a row, with Hover for a grey row under the mouse; no button background role
# v3.1.31: Selected rows that are not the focused row are grey; a found editor row is framed
# v3.1.30: The sample message buttons hold the five of the Dialogs menu, in its order
# v3.1.29: CMessageBox::discard; Discard... in the Dialogs menu; the editor's unsaved question uses it; base boxes reordered
# v3.1.28: The Messages colours: Critical (was Danger), Information and Question; message box icons in them; the Dialogs menu
# v3.1.27: Sunken and raised frames drawn by the library in the new frame colours; the Frames section
# v3.1.26: The colour system without percentages: fixed base colours, own colours with a tick box, base colours in
#          four groups, Shadow and Gradient, colours with opacity (#rrggbbaa), the circle colours of the round buttons
# v3.1.25: The UI Theme Editor samples: the 3-dot menu in the Settings window's corner and the main window's tab bar
# v3.1.24: The UI Theme Editor keeps its own Language, Theme and UI scaling for the next start
# v3.1.23: The colour editor: a click on the selected sample row opens Selection and focus
# v3.1.22: The colour editor: the four buttons back in the top row
# v3.1.21: The colour editor: the picker shows every change at once; Cancel puts the old colour back
# v3.1.20: The colour editor: its buttons above the section; a cogwheel opens its own Settings window
# v3.1.19: The UI Theme Editor samples: one row stays selected, a click does not change it
# v3.1.18: The colour editor: Foreground and Background columns; the code names in each caption
# v3.1.17: The colour editor: a text and its background on one row, a preview of each text
# v3.1.16: The colour editor: every role a plain colour patch; roles saved as plain colours
# v3.1.15: The preview panel behaves as Chrono IP Scanner's; the UI Theme Editor round 3
# v3.1.14: The preview panel part; the UI Theme Editor round 2
# v3.1.13: The UI Theme Editor; UI theme files, the built-in themes as files
# v3.0.12: UI theme part 2: the colour table and per-window colours; test_colour_table, test_window_colours
# v2.2.11: One loop draws every tick mark (decision 268); list rows divide the room their window states (decision 270)
# v2.2.10: List and tree rows scale exactly with the program; test_row_heights
# v2.2.9: The library's texts translated in 12 languages; test_translations
# v2.2.8: Regional Formats: names in the program's language, the date together at the top, the legend at the right edge,
#         headings Short date and Long date; the library's translation catalog; the example shows every group in 13 languages
# v2.1.7: The example shows its saved scaling
# v2.1.6: useTheme in the README and docs/look-and-scaling.md; the example shows its saved theme and follows the desktop
# v2.1.5: useTheme shows a theme's named colours and palette together; the example shows its theme
# v2.1.4: Regional Formats: a short date in a format of the user's own (Custom), and the long date
# v2.0.3: An Import of a file with the old localization keys no longer counts them as skipped
# v2.0.2: Localization is renamed Regional Formats: regional_formats/, CRegionalFormats, CRegionalFormatsSection
# v1.1.1: Every group has its own tests; README.md is the guide for switching a program to the library
# v1.1.0: The update: CUpdateCheck, CUpdater and CUpdateDialog; Network and Concurrent, DBus on Linux
# v1.0.0: Initial release: the windows with sections, the message box, the About box, the look and scaling,
#         pop-up placement, localization and restart

# A program adds the library with FetchContent and links the target chrono_cpp (README.md).
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(QT_NO_PRIVATE_MODULE_WARNING ON)  # said for the headers of Qt's own key mapper, which are used on purpose
find_package(Qt6 REQUIRED COMPONENTS Core Gui GuiPrivate Widgets Svg Network Concurrent)
if(NOT WIN32)
    find_package(Qt6 REQUIRED COMPONENTS DBus)
endif()

add_library(chrono_cpp STATIC
    src/chrono/about_box/c_about_box.cpp
    src/chrono/regional_formats/c_regional_formats.cpp
    src/chrono/dialog/c_dialog.cpp
    src/chrono/dialog/c_dialog_box.cpp
    src/chrono/dialog/c_dialog_window.cpp
    src/chrono/dialog/c_save_file_dialog.cpp
    src/chrono/dialog/file_name.cpp
    src/chrono/dialog/c_window_blocker.cpp
    src/chrono/dialog/c_wrapped_label.cpp
    src/chrono/dialog/title_bar_buttons.cpp
    src/chrono/drag_and_drop/drop_answer.cpp
    src/chrono/look/exact_font.cpp
    src/chrono/look/indented_menu_style.cpp
    src/chrono/look/library_look.cpp
    src/chrono/look/window_centring.cpp
    src/chrono/look/program_scale.cpp
    src/chrono/look/scaled_sizes.cpp
    src/chrono/look/scaled_style.cpp
    src/chrono/look/c_custom_ui_theme.cpp
    src/chrono/look/theme.cpp
    src/chrono/look/theme_painter.cpp
    src/chrono/look/toolbar_icon.cpp
    src/chrono/look/underlined_letters.cpp
    src/chrono/look/colour_table.cpp
    src/chrono/look/contrast.cpp
    src/chrono/look/ui_theme_file.cpp
    src/chrono/look/ui_theme_ini.cpp
    src/chrono/look/ui_theme_json.cpp
    src/chrono/look/ui_theme_xml.cpp
    src/chrono/look/busy_progress.cpp
    src/chrono/look/role_background.cpp
    src/chrono/look/window_colours.cpp
    src/chrono/look/window_place.cpp
    src/chrono/message_box/c_message_box.cpp
    src/chrono/icon_button/c_icon_button.cpp
    src/chrono/popup_placement/c_popup_placement.cpp
    src/chrono/program_restart/c_program_restart.cpp
    src/chrono/sections_window/c_key_pairs.cpp
    src/chrono/sections_window/c_keyboard_layout.cpp
    src/chrono/sections_window/c_page_search.cpp
    src/chrono/sections_window/c_row_ends.cpp
    src/chrono/sections_window/c_section_divider.cpp
    src/chrono/sections_window/c_scale_slider.cpp
    src/chrono/sections_window/c_search_field.cpp
    src/chrono/preview_panel/c_preview_panel.cpp
    src/chrono/sections_window/c_section_keys.cpp
    src/chrono/sections_window/c_sections_window.cpp
    src/chrono/sections_window/c_settings_buttons.cpp
    src/chrono/sections_window/c_settings_file.cpp
    src/chrono/sections_window/c_settings_section.cpp
    src/chrono/sections_window/c_preferences_window.cpp
    src/chrono/import_export/c_existing_file_dialog.cpp
    src/chrono/import_export/c_import_export.cpp
    src/chrono/import_export/c_parts_dialog.cpp
    src/chrono/import_export/c_window_parts.cpp
    src/chrono/import_export/export_file.cpp
    src/chrono/import_export/import_sentences.cpp
    src/chrono/vs_code_themes/json_with_comments.cpp
    src/chrono/vs_code_themes/vs_code_colours.cpp
    src/chrono/vs_code_themes/vs_code_table.cpp
    src/chrono/vs_code_themes/vs_code_theme.cpp
    src/chrono/vs_code_themes/vs_code_ui_colours.cpp
    src/chrono/sections_window/c_settings_window.cpp
    src/chrono/sections_window/c_window_look.cpp
    src/chrono/sections_window/pages/c_general_section.cpp
    src/chrono/sections_window/pages/c_keyboard_shortcuts_section.cpp
    src/chrono/sections_window/pages/c_key_catcher.cpp
    src/chrono/sections_window/pages/c_key_question.cpp
    src/chrono/sections_window/pages/c_regional_formats_section.cpp
    src/chrono/sections_window/pages/c_reassign_words.cpp
    src/chrono/sections_window/pages/c_shortcuts_window.cpp
    src/chrono/updates/c_update_check.cpp
    src/chrono/updates/c_update_steps.cpp
    src/chrono/updates/c_updater.cpp
)
target_include_directories(chrono_cpp PUBLIC src)
target_link_libraries(chrono_cpp PUBLIC Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Svg Qt6::Network Qt6::Concurrent)
# Qt's own key mapper, for the key under a sign. Only its headers: a program doesn't have to look for them.
target_include_directories(chrono_cpp SYSTEM PRIVATE
    $<TARGET_PROPERTY:Qt6::GuiPrivate,INTERFACE_INCLUDE_DIRECTORIES> $<TARGET_PROPERTY:Qt6::CorePrivate,INTERFACE_INCLUDE_DIRECTORIES>)
if(NOT WIN32)
    target_link_libraries(chrono_cpp PUBLIC Qt6::DBus)
endif()
target_compile_options(chrono_cpp PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4,-Wall;-Wextra;-Wpedantic>")

# Its own icons, which a program's own icons of the same name replace, and the fonts of the exact font sizes
qt_add_resources(chrono_cpp chrono_cpp_icons PREFIX "/chrono" BASE art
    FILES
    art/icons-dark/cancel.svg
    art/icons-dark/close.svg
    art/icons-dark/delete.svg
    art/icons-dark/drive.svg
    art/icons-dark/file.svg
    art/icons-dark/folder-new.svg
    art/icons-dark/folder-up.svg
    art/icons-dark/folder.svg
    art/icons-dark/go-back.svg
    art/icons-dark/go-forward.svg
    art/icons-dark/message-critical.svg
    art/icons-dark/message-information.svg
    art/icons-dark/message-question.svg
    art/icons-dark/message-success.svg
    art/icons-dark/message-warning.svg
    art/icons-dark/ok.svg
    art/icons-dark/search.svg
    art/icons-dark/toolbar-more.svg
    art/icons-dark/view-detail.svg
    art/icons-dark/view-list.svg
    art/icons-light/cancel.svg
    art/icons-light/close.svg
    art/icons-light/delete.svg
    art/icons-light/drive.svg
    art/icons-light/file.svg
    art/icons-light/folder-new.svg
    art/icons-light/folder-up.svg
    art/icons-light/folder.svg
    art/icons-light/go-back.svg
    art/icons-light/go-forward.svg
    art/icons-light/message-critical.svg
    art/icons-light/message-information.svg
    art/icons-light/message-question.svg
    art/icons-light/message-success.svg
    art/icons-light/message-warning.svg
    art/icons-light/ok.svg
    art/icons-light/search.svg
    art/icons-light/toolbar-more.svg
    art/icons-light/view-detail.svg
    art/icons-light/view-list.svg)
# The built-in UI themes, as UI theme files; and those of 4.0.71, which every file is read onto (D-066)
qt_add_resources(chrono_cpp chrono_cpp_ui_themes PREFIX "/chrono" BASE src
    FILES src/ui-themes/ui-theme-dark.json src/ui-themes/ui-theme-light.json src/ui-themes/ui-theme-high-contrast-dark.json src/ui-themes/ui-theme-high-contrast-light.json
    src/ui-themes/ui-theme-dark-4.0.71.json src/ui-themes/ui-theme-light-4.0.71.json)
qt_add_resources(chrono_cpp chrono_cpp_vs_code_themes PREFIX "/chrono" BASE src/chrono FILES src/chrono/vs_code_themes/vs-code-ui-colours.json)
qt_add_resources(chrono_cpp chrono_cpp_fonts PREFIX "/"
    FILES fonts/NotoSans-Regular.ttf fonts/NotoSans-Bold.ttf fonts/NotoSansMono-Regular.ttf)

# The tests and the example program, only when the library is built on its own
if(PROJECT_IS_TOP_LEVEL)
    enable_testing()
    include(cmake/translations.cmake)
    add_subdirectory(tests)
    add_subdirectory(example)
    add_subdirectory(ui-theme-editor)
endif()
