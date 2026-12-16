# libFuzzer harness (Milestone 6). Build with Clang:
#   cmake -S . -B build-fuzz -DCCSDS_RX_BUILD_FUZZ=ON -DCMAKE_C_COMPILER=clang
#   cmake --build build-fuzz

add_executable(ccsds_rx_fuzz fuzz_frame.c)
target_link_libraries(ccsds_rx_fuzz PRIVATE ccsds_rx::ccsds_rx)
target_include_directories(ccsds_rx_fuzz PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)
if(MSVC)
    target_compile_options(ccsds_rx_fuzz PRIVATE /W4)
else()
    target_compile_options(ccsds_rx_fuzz PRIVATE -Wall -Wextra -Wpedantic -Werror -fsanitize=fuzzer,address,undefined)
    target_link_options(ccsds_rx_fuzz PRIVATE -fsanitize=fuzzer,address,undefined)
endif()
