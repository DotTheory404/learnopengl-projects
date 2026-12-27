#include "common/Camera.h"
#include "common/Debug.h"
#include "common/GlfwContext.h"
#include "common/Shader.h"
#include "common/Texture2D.h"
#include "CubeMesh.h"
#include "GpuMesh3D.h"
#include "InputRig.h"
#include "HouseScene.h"


#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>

namespace {

    float computeVerticalFovRadians(float baseFovDeg, float aspect) {
        const float baseFovRad = glm::radians(baseFovDeg);
        if (aspect >= 1.0f || aspect <= 0.0f) {
            return baseFovRad;
        }

        const float halfHorizontalTan = std::tan(baseFovRad * 0.5f);
        const float adjustedHalfVerticalTan = halfHorizontalTan / aspect;
        const float adjustedFovRad = 2.0f * std::atan(adjustedHalfVerticalTan);
        return std::min(adjustedFovRad, glm::radians(125.0f));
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

#ifndef NDEBUG
    gl_common::initOpenGLDebug({
        .synchronous = true,
        .breakOnHighSeverity = true,
        .logNotifications = false
        });
#endif

    {
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        //glEnable(GL_FRAMEBUFFER_SRGB);
        //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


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

        gl_common::Camera camera({ -9.0f, 10.0f, 20.0f }, -70.0f, -22.0f, 60.0f);
        p1::InputRig inputRig(camera, { .moveSpeed = 6.0f, .mouseSensitivity = 0.12f, .maxDeltaSeconds = 0.05f });
        inputRig.attach(window);

        //constexpr glm::vec3 kFogColor{ 0.094f, 0.027f, 0.231f };
        constexpr glm::vec3 kFogColor{ 0.0f, 0.0f, 0.0f };
        constexpr float kFogStart = 4.0f;
        constexpr float kFogDensity = 0.055f;

        auto bindStaticUniforms = [&]() {
            shader.bind();
            shader.setInt("uAlbedo", 0);
            shader.setVec3("uFogColor", kFogColor);
            shader.setFloat("uFogStart", kFogStart);
            shader.setFloat("uFogDensity", kFogDensity);
            };

        const p1::HouseLayoutConfig houseConfig{
            .gridSize = 13,
            .cubeSize = 1.0f,
            .gap = 0.06f,
            .spinAmplitude = 0.06f
        };

        bindStaticUniforms();

        auto houseBlocks = p1::buildHouseInstances(
            houseConfig,
            0.0f
        );

        double titleTimer = 0.0;
        int framesSinceTitleUpdate = 0;

        while (!glfwWindowShouldClose(window)) {
            const double currentTimeSeconds = glfwGetTime();
            bool reloadRequested = false;
            inputRig.update(window, currentTimeSeconds, reloadRequested);

            if (reloadRequested && shader.reload()) {
                bindStaticUniforms();
            }

            int framebufferWidth = 0;
            int framebufferHeight = 0;
            glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
            if (framebufferWidth <= 0 || framebufferHeight <= 0) {
                glfwPollEvents();
                continue;
            }

            glViewport(0, 0, framebufferWidth, framebufferHeight);

            glClearColor(kFogColor.r, kFogColor.g, kFogColor.b, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            const float aspectRatio =
                static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight);
            const float verticalFovRad = computeVerticalFovRadians(camera.fovDeg(), aspectRatio);

            const glm::mat4 view = camera.viewMatrix();
            const glm::mat4 projection = glm::perspective(verticalFovRad, aspectRatio, 0.1f, 100.0f);

            shader.bind();
            albedo.bind(0);
            shader.setMat4("uView", view);
            shader.setMat4("uProjection", projection);

            const float elapsed = static_cast<float>(currentTimeSeconds);
            houseBlocks = p1::buildHouseInstances(houseConfig, elapsed);

           for (const auto& block : houseBlocks) {
              shader.setMat4("uModel", block.model);
              shader.setVec4("uTint", block.tint);
              cubeGpu.draw();
           }

           titleTimer += currentTimeSeconds;
           ++framesSinceTitleUpdate;
           if (framesSinceTitleUpdate >= 30) {
               const double avgMs = (1000.0 / 30.0); 
               const std::string title = "P1 - " + std::to_string(avgMs) + " ms";
               glfwSetWindowTitle(window, title.c_str());
               framesSinceTitleUpdate = 0;
           }


            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    return 0;
}
