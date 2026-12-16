cmake_minimum_required(VERSION 3.15)
project(laba33 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_library(smart_ptr INTERFACE)
target_include_directories(smart_ptr INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(smart_ptr INTERFACE Threads::Threads)

add_executable(laba33 src/main.cpp)
target_link_libraries(laba33 PRIVATE smart_ptr)

add_subdirectory(benchmarks)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
