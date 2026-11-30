cmake_minimum_required(VERSION 3.20)
project(stack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(stack main.cpp)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(stack_tests test/test_stack.cpp test/test_queue.cpp)
    target_link_libraries(stack_tests PRIVATE GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(stack_tests)
endif()
