
cmake_minimum_required(VERSION 3.16)

project(CreatorReach VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main application
add_executable(CreatorReach main.cpp)

# Unit testing
enable_testing()

add_executable(CreatorReachTests tests.cpp)

add_test(
    NAME CreatorReachUnitTests
    COMMAND CreatorReachTests
)
