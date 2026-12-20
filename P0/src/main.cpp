#include "common/Debug.h"
#include "common/Shader.h"
#include "common/Texture2D.h"
#include "StarMesh.h"
#include "GpuMesh.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include <filesystem>
#include <iostream>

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

    GLFWwindow* window = glfwCreateWindow(720, 720, "P0 - Scene Composition", nullptr, nullptr);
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

    {
        glEnable(GL_DEPTH_TEST);

        const std::filesystem::path exeDir =
            (argc > 0) ? std::filesystem::absolute(argv[0]).parent_path()
            : std::filesystem::current_path();

        gl_common::Shader shader(exeDir / "shaders" / "quad.vert", exeDir / "shaders" / "quad.frag");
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

        p0::GpuMesh starGpu(p0::buildStarMesh(0.72f, 0.30f));
        p0::GpuMesh circleGpu(p0::buildCircleMesh(0.5f, 48));

        shader.bind();
        shader.setInt("uAlbedo", 0);

        auto drawObject = [&](const p0::GpuMesh& gpu,
            glm::vec2 offset, float scale, float depth, glm::vec3 tint) {
                shader.setVec2("uOffset", offset);
                shader.setFloat("uScale", scale);
                shader.setFloat("uDepth", depth);
                shader.setVec3("uTint", tint);
                gpu.draw();
            };

        while (!glfwWindowShouldClose(window)) {
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }

            glClearColor(0.12f, 0.14f, 0.18f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.bind();
            albedo.bind(0);

            int fbW = 0, fbH = 0;
            glfwGetFramebufferSize(window, &fbW, &fbH);
            if (fbW > 0 && fbH > 0) {
                const float aspect = static_cast<float>(fbW) / static_cast<float>(fbH);
                const glm::vec2 aspectScale = (aspect >= 1.0f)
                    ? glm::vec2(1.0f / aspect, 1.0f)
                    : glm::vec2(1.0f, aspect);
                shader.setVec2("uAspectScale", aspectScale);
            }

            drawObject(starGpu, { -0.45f,  0.45f }, 0.45f, -0.3f, { 1.0f, 0.85f, 0.3f });
            drawObject(starGpu, { -0.30f,  0.35f }, 0.55f, 0.2f, { 0.4f, 0.8f, 1.0f });

            drawObject(circleGpu, { 0.35f, -0.45f }, 0.65f, 0.1f, { 0.9f, 0.95f, 1.0f });
            drawObject(circleGpu, { 0.35f, -0.05f }, 0.48f, 0.0f, { 0.95f, 0.98f, 1.0f });
            drawObject(circleGpu, { 0.35f,  0.25f }, 0.34f, -0.1f, { 1.0f, 1.0f, 1.0f });
            drawObject(circleGpu, { 0.29f,  0.28f }, 0.06f, -0.2f, { 0.1f, 0.1f, 0.1f });
            drawObject(circleGpu, { 0.41f,  0.28f }, 0.06f, -0.2f, { 0.1f, 0.1f, 0.1f });

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
