cmake_minimum_required(VERSION 3.16)
project(lab1_smart_ptrs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(smart_ptr INTERFACE)
target_include_directories(smart_ptr INTERFACE include)

add_executable(demo src/main.cpp)
target_link_libraries(demo PRIVATE smart_ptr)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

add_executable(smart_ptr_gui
    src/gui/gui_main.cpp
    src/gui/MainWindow.cpp
    src/gui/UnqPtrTab.cpp
    src/gui/ShrdPtrTab.cpp
    src/gui/ArrayTab.cpp
    src/gui/BenchmarkTab.cpp
)
target_include_directories(smart_ptr_gui PRIVATE src/gui ${GTK3_INCLUDE_DIRS})
target_link_libraries(smart_ptr_gui PRIVATE smart_ptr ${GTK3_LIBRARIES})

enable_testing()
add_subdirectory(tests)
add_subdirectory(benchmarks)