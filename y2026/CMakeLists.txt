add_subdirectory(src)
add_subdirectory(tests)

add_custom_target(run-2026
    COMMAND aoc-2026
    DEPENDS aoc-2026
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    COMMENT "Run AoC (2026)")
add_custom_target(test-2026
    COMMAND tests-2026
    DEPENDS tests-2026
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    COMMENT "Test AoC (2026)")

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/inputs DESTINATION ${CMAKE_BINARY_DIR}/y2026/)
