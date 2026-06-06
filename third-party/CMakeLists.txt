### glfw, fmt, imgui, glad, tinyloader, glm, stb_image



## glfw
add_subdirectory(./glfw-3.4)
### fmt
add_subdirectory(./fmt)
### imgui
add_library(imgui-lib INTERFACE)
set(IMGUI_SOURCE
    ./imgui/imgui_draw.cpp
    ./imgui/imgui_tables.cpp
    ./imgui/imgui_widgets.cpp
    ./imgui/imgui.cpp
    ./imgui/imgui_demo.cpp)
set(IMGUI_IMPL
    ./imgui/backends/imgui_impl_glfw.cpp
    ./imgui/backends/imgui_impl_opengl3.cpp
)
target_sources(imgui-lib
    INTERFACE ${IMGUI_SOURCE} ${IMGUI_IMPL}
    INTERFACE
    FILE_SET HEADERS
    BASE_DIRS ./imgui ./imgui/backends
    FILES ./imgui/backends/imgui_impl_opengl3_loader.h
    ./imgui/backends/imgui_impl_glfw.h
    ./imgui/imgui.h
)
### glad
add_library(glad-lib)
target_sources(glad-lib
    PRIVATE ./glad/src/glad.c
    PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ./glad/include
    FILES ./glad/include/glad/glad.h
)
### tinyloader
add_library(tinyloader-lib "tinyloader/tiny_obj_loader.cpp")
target_sources(tinyloader-lib
    INTERFACE
    FILE_SET HEADERS
    BASE_DIRS "tinyloader/"
    FILES
    "tinyloader/tiny_obj_loader.h")
### glm
add_subdirectory("glm/")

### stb image
add_library(stb_img-lib ./stb_image/stb_image.c)
target_include_directories(stb_img-lib PUBLIC ./stb_image)