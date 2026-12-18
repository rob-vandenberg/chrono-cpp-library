# --- Version ------------------------------------------------------------
# example/CMakeLists.txt 2.0.2

# --- Version history ----------------------------------------------------
# v2.0.2: Regional Formats in place of Localization
# v1.0.0: Initial release

# The example program: a Settings window with the General, Regional Formats and Keyboard shortcuts pages.
add_executable(chrono-cpp-library-example main.cpp)
target_compile_options(chrono-cpp-library-example PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(chrono-cpp-library-example PRIVATE chrono_cpp)
# It builds and starts offscreen, and its window opens with its three pages.
add_test(NAME example_program COMMAND chrono-cpp-library-example --check)
set_tests_properties(example_program PROPERTIES TIMEOUT 20 ENVIRONMENT "QT_QPA_PLATFORM=offscreen" PASS_REGULAR_EXPRESSION "PASS: 3 sections")
