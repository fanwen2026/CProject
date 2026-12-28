add_executable(test_greet test_greet.c)
target_link_libraries(test_greet PRIVATE core project_warnings)

add_test(NAME greet COMMAND test_greet)

# Treat any "FAIL " line on stderr/stdout as a hard test failure, even if the
# process happens to exit 0.
set_tests_properties(greet PROPERTIES FAIL_REGULAR_EXPRESSION "FAIL ")

add_executable(test_linked_list test_linked_list.c)
target_link_libraries(test_linked_list PRIVATE core project_warnings)

add_test(NAME linked_list COMMAND test_linked_list)
set_tests_properties(linked_list PROPERTIES FAIL_REGULAR_EXPRESSION "FAIL ")