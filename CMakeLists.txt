cmake_minimum_required(VERSION 3.15)
project(CourseRegistrationSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(app main.cpp ${SOURCES} "tests/Test_Department.cpp")
target_include_directories(app PRIVATE src)

file(GLOB TESTS CONFIGURE_DEPENDS tests/*.cpp)
foreach(test_file IN LISTS TESTS)
    get_filename_component(test_name ${test_file} NAME_WE)
    add_executable(${test_name} ${test_file} ${SOURCES} "tests/Test_Department.cpp")
    target_include_directories(${test_name} PRIVATE src)
endforeach()
