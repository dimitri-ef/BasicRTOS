enable_testing()

set(TEST_NAME "test_list")

add_executable(${TEST_NAME}
    src/main.c
    src/list_test.c
)

target_include_directories(${TEST_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(${TEST_NAME} PRIVATE basicRTOS)

add_test(NAME test_empty_list               COMMAND ${TEST_NAME} test_empty_list)
add_test(NAME test_empty_item               COMMAND ${TEST_NAME} test_empty_item)
add_test(NAME test_push_back_one            COMMAND ${TEST_NAME} test_push_back_one)
add_test(NAME test_push_back_multiple       COMMAND ${TEST_NAME} test_push_back_multiple)
add_test(NAME test_push_front_one           COMMAND ${TEST_NAME} test_push_front_one)
add_test(NAME test_push_front_multiple      COMMAND ${TEST_NAME} test_push_front_multiple)
add_test(NAME test_insert_one               COMMAND ${TEST_NAME} test_insert_one)
# add_test(NAME test_insert_multiple          COMMAND ${TEST_NAME} test_insert_multiple)