find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    if(MSVC)
        set(gtest_force_shared_crt ON CACHE BOOL "Use the shared MSVC runtime for GoogleTest")
    endif()
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
endif()

if(TARGET GTest::gtest_main)
    set(gtest_main_target GTest::gtest_main)
else()
    set(gtest_main_target GTest::Main)
endif()

add_executable(test_unqptr test_unqptr.cpp)
target_link_libraries(test_unqptr PRIVATE smart_ptr ${gtest_main_target})
add_test(NAME test_unqptr COMMAND test_unqptr)

add_executable(test_shrdptr test_shrdptr.cpp)
find_package(Threads REQUIRED)
target_link_libraries(test_shrdptr PRIVATE smart_ptr ${gtest_main_target} Threads::Threads)
add_test(NAME test_shrdptr COMMAND test_shrdptr)

add_executable(test_dynamic_array test_dynamic_array.cpp)
target_link_libraries(test_dynamic_array PRIVATE smart_ptr ${gtest_main_target})
add_test(NAME test_dynamic_array COMMAND test_dynamic_array)

add_executable(test_polymorphism test_polymorphism.cpp)
target_link_libraries(test_polymorphism PRIVATE smart_ptr ${gtest_main_target})
add_test(NAME test_polymorphism COMMAND test_polymorphism)
