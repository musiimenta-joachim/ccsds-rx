cmake_minimum_required(VERSION 3.16)
project(ccsds_rx VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(CCSDS_RX_BUILD_TESTS "Build tests" ON)
option(CCSDS_RX_BUILD_SHARED "Build shared library" ON)
option(CCSDS_RX_BUILD_FUZZ "Build libFuzzer harness (requires Clang)" OFF)
option(CCSDS_RX_BUILD_BENCH "Build benchmarks" OFF)
option(CCSDS_RX_BUILD_EXAMPLES "Build examples" ON)

add_library(ccsds_rx_static STATIC
    src/ccsds_rx.c
    src/crc.c
    src/frame.c
    src/channel.c
    src/reassembly.c
    src/recovery.c
    src/events.c
)
target_include_directories(ccsds_rx_static
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)
set_target_properties(ccsds_rx_static PROPERTIES OUTPUT_NAME ccsds_rx)

if(CCSDS_RX_BUILD_SHARED)
    add_library(ccsds_rx_shared SHARED
        src/ccsds_rx.c
        src/crc.c
        src/frame.c
        src/channel.c
        src/reassembly.c
        src/recovery.c
        src/events.c
    )
    target_include_directories(ccsds_rx_shared
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src
    )
    set_target_properties(ccsds_rx_shared PROPERTIES OUTPUT_NAME ccsds_rx)
endif()

# Convenience alias for tests/examples.
add_library(ccsds_rx::ccsds_rx ALIAS ccsds_rx_static)

if(MSVC)
    target_compile_options(ccsds_rx_static PRIVATE /W4 /WX)
    if(CCSDS_RX_BUILD_SHARED)
        target_compile_options(ccsds_rx_shared PRIVATE /W4 /WX)
    endif()
else()
    target_compile_options(ccsds_rx_static PRIVATE -Wall -Wextra -Wpedantic -Werror)
    if(CCSDS_RX_BUILD_SHARED)
        target_compile_options(ccsds_rx_shared PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endif()

if(CCSDS_RX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(CCSDS_RX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(CCSDS_RX_BUILD_BENCH)
    add_subdirectory(bench)
endif()

if(CCSDS_RX_BUILD_FUZZ)
    add_subdirectory(fuzz)
endif()
