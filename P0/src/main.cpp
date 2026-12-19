#include "common/Debug.h"
#include "common/Shader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <filesystem>
#include <iostream>

#include <cmath>
#include <numbers>
#include <vector>

#include <cstddef>

namespace {

struct Vertex2D {
    float x;
    float y;
    float u;
    float v;
};

struct StarMesh {
    std::vector<Vertex2D> vertices;
    std::vector<unsigned int> indices;
};

StarMesh buildStarMesh(float outerRadius, float innerRadius) {
    constexpr int points = 5;
    constexpr int ringCount = points * 2; 
    constexpr float startAngle = -std::numbers::pi_v<float> / 2.0f;
    constexpr float step = std::numbers::pi_v<float> / static_cast<float>(points);

    StarMesh mesh;
    mesh.vertices.reserve(1 + ringCount);
    mesh.indices.reserve(ringCount * 3);

    mesh.vertices.push_back({ 0.0f, 0.0f, 0.5f, 0.5f });

    for (int i = 0; i < ringCount; ++i) {
        const float angle = startAngle + step * static_cast<float>(i);
        const float r = (i % 2 == 0) ? outerRadius : innerRadius;
        const float x = r * std::cos(angle);
        const float y = r * std::sin(angle);

        const float u = 0.5f + 0.5f * x;
        const float v = 0.5f + 0.5f * y;

        mesh.vertices.push_back({ x, y, u, v });
    }

    for (int i = 0; i < ringCount; ++i) {
        const unsigned int curr = static_cast<unsigned int>(1 + i);
        const unsigned int next = static_cast<unsigned int>(1 + ((i + 1) % ringCount));

        mesh.indices.push_back(0);
        mesh.indices.push_back(next);
        mesh.indices.push_back(curr);
    }

    return mesh;
}


    void framebufferSizeCallback(GLFWwindow*, int width, int height) {
        glViewport(0, 0, width, height);
    }

    GLuint loadTexture2D(const std::filesystem::path& path) {
        if (!std::filesystem::exists(path)) {
            std::cerr << "[Texture] File not found: " << path.string() << '\n';
            return 0;
        }

        stbi_set_flip_vertically_on_load(1);

        int width = 0;
        int height = 0;
        int channels = 0;
        unsigned char* pixels = stbi_load(path.string().c_str(), &width, &height, &channels, 0);
        if (!pixels) {
            std::cerr << "[Texture] Failed to decode image: " << path.string() << '\n';
            return 0;
        }

        GLenum internalFormat = GL_RGB8;
        GLenum dataFormat = GL_RGB;
        if (channels == 1) {
            internalFormat = GL_R8;
            dataFormat = GL_RED;
        }
        else if (channels == 3) {
            internalFormat = GL_RGB8;
            dataFormat = GL_RGB;
        }
        else if (channels == 4) {
            internalFormat = GL_RGBA8;
            dataFormat = GL_RGBA;
        }
        else {
            std::cerr << "[Texture] Unsupported channel count (" << channels << ") in "
                << path.string() << '\n';
            stbi_image_free(pixels);
            return 0;
        }

        GLuint texture = 0;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(internalFormat),
            width, height, 0, dataFormat, GL_UNSIGNED_BYTE, pixels);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
        stbi_image_free(pixels);
        return texture;
    }

} // namespace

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

    const GLuint texture = loadTexture2D(exeDir / "assets" / "test.jpg");
    if (texture == 0) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    const StarMesh star = buildStarMesh(0.72f, 0.30f);

    GLuint vao = 0, vbo = 0, ebo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(star.vertices.size() * sizeof(Vertex2D)),
        star.vertices.data(),
        GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(star.indices.size() * sizeof(unsigned int)),
        star.indices.data(),
        GL_STATIC_DRAW);

    constexpr GLsizei stride = sizeof(Vertex2D);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex2D, x)));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex2D, u)));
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
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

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
    glDeleteTextures(1, &texture);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
