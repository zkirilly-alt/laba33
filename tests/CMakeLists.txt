include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
FetchContent_MakeAvailable(googletest)

add_executable(lab1_tests
    test_unqptr.cpp
    test_shrdptr.cpp
    test_polymorphism.cpp
    test_dynamic_array.cpp
)
target_link_libraries(lab1_tests PRIVATE smart_ptr GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(lab1_tests)