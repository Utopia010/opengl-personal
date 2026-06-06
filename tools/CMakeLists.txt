add_library(myTools obj.cpp ReadFile.cpp ShaderProgram.cpp)
target_include_directories(myTools PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(myTools PUBLIC fmt::fmt glm::glm tinyloader-lib glad-lib stb_img-lib)