find_package(GTest REQUIRED)

add_executable(test_unqptr test_unqptr.cpp)
target_link_libraries(test_unqptr PRIVATE smart_ptr GTest::gtest GTest::gtest_main)
add_test(NAME test_unqptr COMMAND test_unqptr)

add_executable(test_shrdptr test_shrdptr.cpp)
target_link_libraries(test_shrdptr PRIVATE smart_ptr GTest::gtest GTest::gtest_main)
add_test(NAME test_shrdptr COMMAND test_shrdptr)

add_executable(test_dynamic_array test_dynamic_array.cpp)
target_link_libraries(test_dynamic_array PRIVATE smart_ptr GTest::gtest GTest::gtest_main)
add_test(NAME test_dynamic_array COMMAND test_dynamic_array)

add_executable(test_polymorphism test_polymorphism.cpp)
target_link_libraries(test_polymorphism PRIVATE smart_ptr GTest::gtest GTest::gtest_main)
add_test(NAME test_polymorphism COMMAND test_polymorphism)