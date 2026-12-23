# --- Version ------------------------------------------------------------
# example/CMakeLists.txt 7.0.85

# --- Version history ----------------------------------------------------
# v7.0.85: The window is called Preferences (D-079)
# v5.1.79: The warnings of Microsoft's compiler on Windows
# v2.2.8: The library's translations carried; the check's line of success
# v2.0.2: Regional Formats in place of Localization
# v1.0.0: Initial release

# The example program: a Preferences window with the General, Regional Formats and Keyboard shortcuts pages.
add_executable(chrono-cpp-library-example main.cpp)
target_compile_options(chrono-cpp-library-example PRIVATE "$<IF:$<CXX_COMPILER_ID:MSVC>,/W4,-Wall;-Wextra;-Wpedantic>")
target_link_libraries(chrono-cpp-library-example PRIVATE chrono_cpp)
chrono_cpp_library_add_translations(chrono-cpp-library-example)
# It builds and starts offscreen, and its window opens with its three pages.
add_test(NAME example_program COMMAND chrono-cpp-library-example --check)
set_tests_properties(example_program PROPERTIES TIMEOUT 20 ENVIRONMENT "QT_QPA_PLATFORM=offscreen" PASS_REGULAR_EXPRESSION "PASS: the window is right")
