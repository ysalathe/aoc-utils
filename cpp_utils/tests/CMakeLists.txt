# array2d
add_executable(test_array2d test_array2d.cpp)
gtest_discover_tests(test_array2d)
target_link_libraries(test_array2d ${GTEST_LIBRARIES} gtest_main pthread cpp_utils)

# input
add_executable(test_input test_input.cpp)
gtest_discover_tests(test_input)
target_link_libraries(test_input ${GTEST_LIBRARIES} gtest_main pthread cpp_utils)

