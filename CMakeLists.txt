cmake_minimum_required(VERSION 3.20)

project(durable_memory_demo LANGUAGES CXX)

# Export compile_commands.json (useful for clang-tidy, tooling, IDEs)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ----------------------------
# Main target
# ----------------------------
add_executable(hello
    src/main.cpp
)

target_include_directories(hello PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# ----------------------------
# Construction Scheduler Visualizer
# ----------------------------
add_executable(construction_visualizer
    construction_scheduler/main_visualizer.cpp
)

target_include_directories(construction_visualizer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
)

# ----------------------------
# Construction Scheduler Export (Component 10.1)
# ----------------------------
add_executable(scheduler_export
    construction_scheduler/main_export.cpp
)

target_include_directories(scheduler_export PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
)

# ----------------------------
# Tests (close "ctest SKIP" loophole)
# ----------------------------
include(CTest)      # defines BUILD_TESTING option (ON by default in many CI setups)
enable_testing()

if(BUILD_TESTING)
    add_executable(smoke_test
        tests/smoke_test.cpp
    )

    target_include_directories(smoke_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )

    add_test(NAME smoke COMMAND smoke_test)
    
    # Validation test for construction_scheduler
    add_executable(validation_test
        tests/validation_test.cpp
    )
    
    target_include_directories(validation_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
    )
    
    add_test(NAME validation COMMAND validation_test)

    # Core data model test
    add_executable(core_model_test
        tests/core_model_test.cpp
    )

    target_include_directories(core_model_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
    )

    add_test(NAME core_model COMMAND core_model_test)

    # CPM Engine test
    add_executable(cpm_engine_test
        tests/cpm_engine_test.cpp
    )

    target_include_directories(cpm_engine_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
    )

    add_test(NAME cpm_engine COMMAND cpm_engine_test)

    # Export functionality test
    add_executable(export_test
        tests/export_test.cpp
    )

    target_include_directories(export_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
    )

    add_test(NAME export COMMAND export_test)
    
    add_executable(error_export_test
        tests/error_export_test.cpp
    )
    
    target_include_directories(error_export_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/construction_scheduler
    )
    
    add_test(NAME error_export COMMAND error_export_test)
endif()
