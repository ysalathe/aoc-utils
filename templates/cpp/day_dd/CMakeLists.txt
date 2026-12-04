# Set the project name
project(aoc_yyyy_day_dd)

include_directories(include)

# Add library
set(MY_LIBRARY ${PROJECT_NAME}_lib)
add_library(${MY_LIBRARY} src/day_dd.cpp)

set_property(TARGET ${MY_LIBRARY} PROPERTY CXX_STANDARD 23)

# Link the cpp_utils library to the library
target_link_libraries(${MY_LIBRARY} PUBLIC cpp_utils fmt::fmt)

# Add an executable
add_executable(${PROJECT_NAME} src/main.cpp)

# Link the library to the executable
target_link_libraries(${PROJECT_NAME} PRIVATE ${MY_LIBRARY})

# find_package(Boost 1.83)
# include_directories(${Boost_INCLUDE_DIRS})

# # Add the test executable
set (test_name test_${PROJECT_NAME})
add_executable(${test_name} test/${test_name}.cpp)
gtest_discover_tests(${test_name} WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# Link the Google Test library and pthread
target_link_libraries(${test_name} ${GTEST_LIBRARIES} ${MY_LIBRARY} gtest_main pthread)

