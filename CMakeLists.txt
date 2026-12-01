cmake_minimum_required(VERSION 3.20)

project(cpu_benchmark
    VERSION 1.0.0
    DESCRIPTION "Standardized Desktop-only CPU Benchmark"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warning flags
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

# Qt 6 integration check
list(APPEND CMAKE_PREFIX_PATH
    "/Users/hantungoprek/Qt/6.5.3/macos"
    "/usr/local/opt/qt"
    "/usr/local/opt/qt@6"
    "/opt/homebrew/opt/qt"
    "/opt/homebrew/opt/qt@6"
)
find_package(Qt6 COMPONENTS Core Widgets QUIET)
if(Qt6_FOUND)
    option(ENABLE_GUI "Build Qt 6 GUI interface" ON)
    message(STATUS "Qt 6 found (version ${Qt6_VERSION}). GUI build enabled by default.")
else()
    option(ENABLE_GUI "Build Qt 6 GUI interface" OFF)
    message(STATUS "Qt 6 not found in default paths. Core and CLI targets will build without GUI.")
endif()

# Core static library
add_library(cpu_benchmark_core STATIC
    src/core/system/os_info.cpp
    src/core/system/cpu_info.cpp
    src/core/system/memory_info.cpp
    src/core/system/cpu_features.cpp
    src/core/benchmark/benchmark_timer.cpp
    src/core/benchmark/benchmark_result.cpp
    src/core/threading/worker_manager.cpp
    src/core/workloads/sieve/sieve_workload.cpp
    src/core/workloads/matrix/matrix_workload.cpp
    src/core/workloads/sha256/sha256.cpp
    src/core/workloads/sha256/sha256_workload.cpp
    src/core/benchmark/benchmark_runner.cpp
    src/core/monitoring/system_monitor.cpp
    src/core/storage/json_export.cpp
    src/core/storage/csv_export.cpp
    src/core/storage/result_storage.cpp
)

target_include_directories(cpu_benchmark_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(cpu_benchmark_core PUBLIC cxx_std_20)

# CLI / Application shell target
add_executable(cpu_benchmark_cli
    src/app/main.cpp
)

target_link_libraries(cpu_benchmark_cli PRIVATE
    cpu_benchmark_core
)

# Testing infrastructure (CTest)
enable_testing()

add_executable(test_system_info
    tests/unit/test_system_info.cpp
)
target_link_libraries(test_system_info PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestSystemInfo COMMAND test_system_info)

add_executable(test_benchmark_core
    tests/unit/test_benchmark_core.cpp
)
target_link_libraries(test_benchmark_core PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestBenchmarkCore COMMAND test_benchmark_core)

add_executable(test_sieve
    tests/unit/test_sieve.cpp
)
target_link_libraries(test_sieve PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestSieve COMMAND test_sieve)

add_executable(test_matrix
    tests/unit/test_matrix.cpp
)
target_link_libraries(test_matrix PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestMatrix COMMAND test_matrix)

add_executable(test_sha256
    tests/unit/test_sha256.cpp
)
target_link_libraries(test_sha256 PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestSHA256 COMMAND test_sha256)

add_executable(test_scheduler
    tests/unit/test_scheduler.cpp
)
target_link_libraries(test_scheduler PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestScheduler COMMAND test_scheduler)

add_executable(test_monitoring_and_storage
    tests/unit/test_monitoring_and_storage.cpp
)
target_link_libraries(test_monitoring_and_storage PRIVATE
    cpu_benchmark_core
)
add_test(NAME TestMonitoringAndStorage COMMAND test_monitoring_and_storage)

# Qt 6 Desktop GUI Target
if(ENABLE_GUI AND Qt6_FOUND)
    set(CMAKE_AUTOMOC ON)

    set(UI_SOURCES
        src/ui/common/theme_manager.cpp
        src/ui/common/benchmark_worker.cpp
        src/ui/dashboard/dashboard_widget.cpp
        src/ui/benchmark/benchmark_widget.cpp
        src/ui/results/results_widget.cpp
        src/ui/history/history_widget.cpp
        src/ui/settings/settings_widget.cpp
        src/ui/about/about_widget.cpp
        src/ui/main_window.cpp
    )

    add_library(cpu_benchmark_ui STATIC
        ${UI_SOURCES}
    )
    target_link_libraries(cpu_benchmark_ui PUBLIC
        cpu_benchmark_core
        Qt6::Core
        Qt6::Widgets
    )

    if(APPLE)
        add_executable(cpu_benchmark_gui MACOSX_BUNDLE
            src/app/gui_main.cpp
        )
        set_target_properties(cpu_benchmark_gui PROPERTIES
            MACOSX_BUNDLE_BUNDLE_NAME "CPU Benchmark"
            MACOSX_BUNDLE_GUI_IDENTIFIER "com.opentrace.cpubenchmark"
            MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
            MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        )
    elseif(WIN32)
        add_executable(cpu_benchmark_gui WIN32
            src/app/gui_main.cpp
        )
    else()
        add_executable(cpu_benchmark_gui
            src/app/gui_main.cpp
        )
    endif()
    target_link_libraries(cpu_benchmark_gui PRIVATE
        cpu_benchmark_ui
    )

    add_executable(test_ui
        tests/unit/test_ui.cpp
    )
    target_link_libraries(test_ui PRIVATE
        cpu_benchmark_ui
    )
    add_test(NAME TestUI COMMAND test_ui)
endif()

# Install & CPack Packaging Configuration
install(TARGETS cpu_benchmark_cli RUNTIME DESTINATION bin)
if(TARGET cpu_benchmark_gui)
    if(APPLE)
        install(TARGETS cpu_benchmark_gui BUNDLE DESTINATION .)
    else()
        install(TARGETS cpu_benchmark_gui RUNTIME DESTINATION bin)
    endif()
endif()

set(CPACK_PACKAGE_NAME "cpu-benchmark")
set(CPACK_PACKAGE_VENDOR "OPENTRACE")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Standardized Desktop-only CPU Benchmark")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "OPENTRACE")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libqt6widgets6, libstdc++6")
include(CPack)



