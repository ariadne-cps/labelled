include(CTest)

set(UNIT_TESTS
    test_value
    test_labelled_mapping
    test_labelled_set
)

foreach(TEST ${UNIT_TESTS})
    add_executable(${TEST} ${TEST}.cpp)
    target_link_libraries(${TEST} PRIVATE ariadne-labelled labelled ariadne-testing)
    add_test(NAME ${TEST} COMMAND $<TARGET_FILE:${TEST}> --concise)
    set_property(TEST ${TEST} PROPERTY LABELS "labelled")
endforeach()

add_custom_target(tests)
add_dependencies(tests ${UNIT_TESTS})
