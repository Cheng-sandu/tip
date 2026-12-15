add_executable(test_sqlcsv
    test_csv.cpp
    test_query.cpp
    test_engine.cpp
)
target_link_libraries(test_sqlcsv PRIVATE sqlcsv_core)
target_compile_definitions(test_sqlcsv PRIVATE
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
)
add_test(NAME sqlcsv_tests COMMAND test_sqlcsv)