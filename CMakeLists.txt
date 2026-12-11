cmake_minimum_required(VERSION 3.20)

project(industrial_pump_guard
    VERSION 0.1.0
    DESCRIPTION "Portable pump-monitoring logic and embedded firmware learning project"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(PUMP_GUARD_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)

add_library(project_warnings INTERFACE)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(project_warnings INTERFACE
        -Wall
        -Wextra
        -Wpedantic
    )
    if(PUMP_GUARD_WARNINGS_AS_ERRORS)
        target_compile_options(project_warnings INTERFACE -Werror)
    endif()
endif()

add_library(pump_guard STATIC
    firmware/common/src/pump_guard.c
)
target_include_directories(pump_guard
    PUBLIC firmware/common/include
)
target_link_libraries(pump_guard PRIVATE project_warnings)

add_executable(test_pump_guard
    tests/unit/test_pump_guard.c
)
target_link_libraries(test_pump_guard
    PRIVATE pump_guard project_warnings
)

enable_testing()
add_test(NAME pump_guard_unit_tests COMMAND test_pump_guard)
