#include "common/Debug.h"
#include "common/Shader.h"
#include "common/Texture2D.h"
#include "StarMesh.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <filesystem>
#include <iostream>

#include <vector>

#include <cstddef>

namespace {

    void framebufferSizeCallback(GLFWwindow*, int width, int height) {
        glViewport(0, 0, width, height);
    }
} 

int main(int argc, char* argv[]) {

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifndef NDEBUG
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(720, 720, "P0 - Textured Quad", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

#ifndef NDEBUG
    gl_common::initOpenGLDebug({
        .synchronous = true,
        .breakOnHighSeverity = true,
        .logNotifications = false
        });
#endif

    const std::filesystem::path exeDir =
        (argc > 0) ? std::filesystem::absolute(argv[0]).parent_path()
        : std::filesystem::current_path();

    gl_common::Shader shader(
        exeDir / "shaders" / "quad.vert",
        exeDir / "shaders" / "quad.frag"
    );
    if (!shader.isValid()) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    const gl_common::Texture2D albedo(exeDir / "assets" / "test.jpg");
    if (!albedo.isValid()) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    const p0::StarMesh star = p0::buildStarMesh(0.72f, 0.30f);

    GLuint vao = 0, vbo = 0, ebo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(star.vertices.size() * sizeof(p0::Vertex2D)),
        star.vertices.data(),
        GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(star.indices.size() * sizeof(unsigned int)),
        star.indices.data(),
        GL_STATIC_DRAW);

    constexpr GLsizei stride = sizeof(p0::Vertex2D);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(p0::Vertex2D, x)));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(p0::Vertex2D, u)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    shader.bind();
    shader.setInt("uAlbedo", 0);

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        glClearColor(0.12f, 0.14f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.bind();
        albedo.bind(0);

        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES,
            static_cast<GLsizei>(star.indices.size()),
            GL_UNSIGNED_INT,
            nullptr);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
