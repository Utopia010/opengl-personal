cmake_minimum_required(VERSION 3.25)
project(imgui-design LANGUAGES CXX C)
include(cmake/tools.cmake)

add_executable(main main.cpp)

# # third pary libs
find_package(OpenGL REQUIRED)
add_subdirectory(./third-party)

target_link_libraries(main
    PRIVATE imgui-lib glfw OpenGL::GL glad-lib fmt::fmt tinyloader-lib myTools stb_img-lib)
print_target_property(main)
print_target_property(imgui-lib)
print_target_property(stb_img-lib)
### myTools
add_subdirectory("tools/")

# check the include paths of main
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/main_includes.txt"
    CONTENT "Resolved Paths for main:\n$<TARGET_PROPERTY:main,INCLUDE_DIRECTORIES>\n")

### test
enable_testing()
add_subdirectory("test/")
add_test(NAME obj_test COMMAND obj_test)
add_test(NAME img_tets COMMAND img_tets)