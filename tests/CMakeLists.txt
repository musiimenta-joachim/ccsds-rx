# Plain C tests. No external test framework required.
# Unimplemented milestone tests are registered but marked DISABLED so CI stays green.
# Enable a test by removing its DISABLED property as you implement the milestone.

function(add_ccsds_test name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE ccsds_rx::ccsds_rx)
    target_include_directories(${name} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../src
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
    )
    if(MSVC)
        target_compile_options(${name} PRIVATE /W4 /WX)
    else()
        target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
    add_test(NAME ${name} COMMAND ${name})
endfunction()

# Smoke test: always runs.
add_ccsds_test(test_smoke unit/test_smoke.c)

# Milestone 1 - Foundations (enable as implemented)
add_ccsds_test(test_crc_vectors vectors/test_crc_vectors.c)
set_tests_properties(test_crc_vectors PROPERTIES DISABLED TRUE)

add_ccsds_test(test_tm_header vectors/test_tm_header.c)
set_tests_properties(test_tm_header PROPERTIES DISABLED TRUE)

add_ccsds_test(test_space_packet vectors/test_space_packet.c)
set_tests_properties(test_space_packet PROPERTIES DISABLED TRUE)

# Milestone 2 - One channel reassembly
add_ccsds_test(test_reassembly_basic unit/test_reassembly_basic.c)
set_tests_properties(test_reassembly_basic PROPERTIES DISABLED TRUE)

# Milestone 3 - Faults
add_ccsds_test(test_faults faults/test_faults.c)
set_tests_properties(test_faults PROPERTIES DISABLED TRUE)

# Milestone 4 - Multiple channels
add_ccsds_test(test_multichannel unit/test_multichannel.c)
set_tests_properties(test_multichannel PROPERTIES DISABLED TRUE)

# Milestone 5 - Salvage mode
add_ccsds_test(test_salvage faults/test_salvage.c)
set_tests_properties(test_salvage PROPERTIES DISABLED TRUE)
