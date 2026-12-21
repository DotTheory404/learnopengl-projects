add_library(common STATIC
    src/Debug.cpp
    src/Shader.cpp
    src/Texture2D.cpp
    src/GlfwContext.cpp 
    src/Camera.cpp)

project_apply_warnings(common)


target_include_directories(common
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(common
    PUBLIC
        glfw
        glm::glm
        glad
        stb
)
