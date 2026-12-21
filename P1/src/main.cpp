#include "common/Camera.h"
#include "common/Debug.h"
#include "common/GlfwContext.h"
#include "common/Shader.h"
#include "common/Texture2D.h"
#include "CubeMesh.h"
#include "GpuMesh3D.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>

namespace {

    struct MouseState {
        gl_common::Camera* camera = nullptr;
        bool firstMouse = true;
        bool captured = true;
        double lastX = 0.0;
        double lastY = 0.0;
        float sensitivity = 0.12f;
    };

    void framebufferSizeCallback(GLFWwindow*, int width, int height) {
        glViewport(0, 0, width, height);
    }

    void cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
        auto* state = static_cast<MouseState*>(glfwGetWindowUserPointer(window));
        if (!state || !state->camera || !state->captured) {
            return;
        }

        if (state->firstMouse) {
            state->lastX = xpos;
            state->lastY = ypos;
            state->firstMouse = false;
            return;
        }

        const float dx = static_cast<float>(xpos - state->lastX) * state->sensitivity;
        const float dy = static_cast<float>(state->lastY - ypos) * state->sensitivity;
        state->lastX = xpos;
        state->lastY = ypos;

        state->camera->rotate(dx, dy);
    }

} // namespace

int main(int argc, char* argv[]) {
#ifndef NDEBUG
    constexpr bool kDebugContext = true;
#else
    constexpr bool kDebugContext = false;
#endif

    gl_common::GlfwContext glfw(1280, 720, "P1 - Transformations & Camera", kDebugContext);
    if (!glfw.isValid()) {
        return -1;
    }

    GLFWwindow* window = glfw.window();
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

#ifndef NDEBUG
    gl_common::initOpenGLDebug({
        .synchronous = true,
        .breakOnHighSeverity = true,
        .logNotifications = false
        });
#endif

    {
        glEnable(GL_DEPTH_TEST);
        //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        const std::filesystem::path exeDir =
            (argc > 0) ? std::filesystem::absolute(argv[0]).parent_path()
            : std::filesystem::current_path();

        gl_common::Shader shader(exeDir / "shaders" / "cube.vert", exeDir / "shaders" / "cube.frag");
        if (!shader.isValid()) {
            return -1;
        }

        const gl_common::Texture2D albedo(
            exeDir / "assets" / "test01.jpg",
            /*flipVertically=*/true,
            /*srgb=*/true
        );
        if (!albedo.isValid()) {
            return -1;
        }

        p1::GpuMesh3D cubeGpu(p1::buildCubeMesh(0.5f));
        if (!cubeGpu.isValid()) {
            return -1;
        }

        gl_common::Camera camera({ 0.0f, 2.5f, 10.0f }, -90.0f, -12.0f, 60.0f);

        MouseState mouseState{ .camera = &camera };
        glfwSetWindowUserPointer(window, &mouseState);
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        glfwSetCursorPosCallback(window, cursorPosCallback);

        shader.bind();
        shader.setInt("uAlbedo", 0);

        double prevTime = glfwGetTime();
        bool prevR = false;
        bool prevTab = false;

        while (!glfwWindowShouldClose(window)) {
            const double now = glfwGetTime();
            const float dt = std::min(static_cast<float>(now - prevTime), 0.05f);
            prevTime = now;

            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }

            const bool rNow = (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS);
            if (rNow && !prevR) {
                if (shader.reload()) {
                    shader.bind();
                    shader.setInt("uAlbedo", 0);
                }
            }
            prevR = rNow;

            const bool tabNow = (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS);
            if (tabNow && !prevTab) {
                mouseState.captured = !mouseState.captured;
                mouseState.firstMouse = true;
                glfwSetInputMode(window, GLFW_CURSOR,
                    mouseState.captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            }
            prevTab = tabNow;

            constexpr float kMoveSpeed = 6.0f;
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.moveForward(dt, kMoveSpeed);
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.moveForward(dt, -kMoveSpeed);
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.moveRight(dt, kMoveSpeed);
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.moveRight(dt, -kMoveSpeed);
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera.moveUp(dt, kMoveSpeed);
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera.moveUp(dt, -kMoveSpeed);

            glClearColor(0.839f, 0.827f, 0.11f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            int fbW = 0, fbH = 0;
            glfwGetFramebufferSize(window, &fbW, &fbH);
            const float aspect = (fbH > 0) ? static_cast<float>(fbW) / static_cast<float>(fbH) : 1.0f;

            const glm::mat4 view = camera.viewMatrix();
            const glm::mat4 proj = glm::perspective(glm::radians(camera.fovDeg()), aspect, 0.1f, 100.0f);

            shader.bind();
            albedo.bind(0);
            shader.setMat4("uView", view);
            shader.setMat4("uProjection", proj);

            constexpr int kGrid = 5;
            constexpr float kSpacing = 2.2f;
            for (int z = 0; z < kGrid; ++z) {
                for (int x = 0; x < kGrid; ++x) {
                    const float wx = (static_cast<float>(x) - 2.0f) * kSpacing;
                    const float wz = (static_cast<float>(z) - 2.0f) * kSpacing;
                    const float wave = std::sin(static_cast<float>(now) * 1.5f + (x + z) * 0.6f) * 0.35f;

                    glm::mat4 model(1.0f);
                    model = glm::translate(model, { wx, wave, wz });
                    model = glm::rotate(model, static_cast<float>(now) * 0.6f + x * 0.3f, { 0.0f, 1.0f, 0.0f });

                    shader.setMat4("uModel", model);
                    shader.setVec3("uTint", { 0.85f + 0.03f * x, 0.90f, 0.95f + 0.01f * z });
                    cubeGpu.draw();
                }
            }

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    return 0;
}
