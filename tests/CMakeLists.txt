# --- Version ------------------------------------------------------------
# tests/CMakeLists.txt 1.0.0

# --- Version history ----------------------------------------------------
# v1.0.0: Initial release: test_settings_window and test_localization, and the example program

find_package(Qt6 REQUIRED COMPONENTS Test)

# Each test runs offscreen, in 20 seconds at most.
function(chrono_cpp_test name)
    add_executable(${name} ${name}.cpp)
    target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(${name} PRIVATE chrono_cpp Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES TIMEOUT 20 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endfunction()

chrono_cpp_test(test_settings_window)
chrono_cpp_test(test_localization)
