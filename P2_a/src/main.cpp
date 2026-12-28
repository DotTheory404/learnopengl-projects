#include "common/Camera.h"
#include "common/Debug.h"
#include "common/GlfwContext.h"
#include "common/Shader.h"

#include "CorridorScene.h"
#include "Geometry.h"
#include "GpuMesh.h"
#include "InputRig.h"
#include "Lighting.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <filesystem>

namespace {

    void bindMaterial(const gl_common::Shader& shader, const p2a::Material& m) {
        shader.setVec3("uMaterial.baseColor", m.baseColor);
        shader.setFloat("uMaterial.ambientScale", m.ambientScale);
        shader.setFloat("uMaterial.diffuseScale", m.diffuseScale);
        shader.setFloat("uMaterial.specularStrength", m.specularStrength);
        shader.setFloat("uMaterial.shininess", m.shininess);
    }

    void applyLightingPreset(p2a::LightRig& lights, int preset) {
        switch (preset) {
        case 1: // DirLight only
            for (auto& p : lights.pointLights) p.enabled = false;
            lights.spotLight.enabled = false;
            break;
        case 2: // PointLights only
            lights.dirLight.enabled = false;
            lights.spotLight.enabled = false;
            break;
        case 3: // SpotLight only
            lights.dirLight.enabled = false;
            for (auto& p : lights.pointLights) p.enabled = false;
            break;
        case 0: // Combo (default)
        default:
            break;
        }
    }

} // namespace


int main(int argc, char* argv[]) {
#ifndef NDEBUG
    constexpr bool kDebugContext = true;
#else
    constexpr bool kDebugContext = false;
#endif
    glfwWindowHint(GLFW_SAMPLES, 4);
    gl_common::GlfwContext glfw(1280, 920, "P2.a - Corridor Lighting Sandbox", kDebugContext);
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

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_FRAMEBUFFER_SRGB);
    glEnable(GL_MULTISAMPLE);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    const std::filesystem::path exeDir =
        (argc > 0) ? std::filesystem::absolute(argv[0]).parent_path()
        : std::filesystem::current_path();

    gl_common::Shader litShader(exeDir / "shaders" / "lit.vert", exeDir / "shaders" / "lit.frag");
    gl_common::Shader lampShader(
        exeDir / "shaders" / "light_source" / "light_source.vert",
        exeDir / "shaders" / "light_source" / "light_source.frag"
    );
    if (!litShader.isValid() || !lampShader.isValid()) {
        return -1;
    }

    p2a::GpuMesh cubeMesh(p2a::buildLitCubeMesh(0.5f));
    p2a::GpuMesh sphereMesh(p2a::buildSphereMesh(0.75f, 28, 20));
    if (!cubeMesh.isValid() || !sphereMesh.isValid()) {
        return -1;
    }

    p2a::CorridorScene corridor(p2a::CorridorConfig{
        .sectionCount = 14,
        .sectionSpacing = 4.5f,
        .halfWidth = 3.6f,
        .columnHeight = 6.5f,
        .columnThickness = 0.75f,
        .beamHeight = 0.9f,
        .floorThickness = 0.5f,
        .includeCenterSphere = false
        });

    p2a::LightRig lights{};
    lights.pointLights[0].position = { 0.0f, 3.2f, -18.0f };
    lights.pointLights[1].position = { 0.0f, 3.2f, -42.0f };
    lights.pointLights[2].enabled = false;
    lights.pointLights[3].enabled = false;

    gl_common::Camera camera({ 0.0f, 2.2f, 2.0f }, -90.0f, -4.0f, 55.0f);

    p2a::InputRig inputRig(camera, {
        .moveSpeed = 8.0f,
        .mouseSensitivity = 0.12f,
        .maxDeltaSeconds = 0.05f
        });
    inputRig.attach(window);

    bool autoMove = false;
    bool showLightMarkers = false;

    const float autoSpeed = 3.5f;

    while (!glfwWindowShouldClose(window)) {
        const auto actions = inputRig.update(window, glfwGetTime());

        if (actions.toggleAutoMove) {
            autoMove = !autoMove;
        }
        if (actions.toggleLightMarkers) {
            showLightMarkers = !showLightMarkers;
        }
        if (actions.reloadShaders) {
            litShader.reload();
            lampShader.reload();
        }

        if (autoMove) {
            glm::vec3 pos = camera.position();
            pos.z -= autoSpeed * actions.deltaSeconds;
            camera.setPosition(pos);
            corridor.recycleBehindCamera(pos.z, 6.0f);
        }

        int fbW = 0, fbH = 0;
        glfwGetFramebufferSize(window, &fbW, &fbH);
        if (fbW <= 0 || fbH <= 0) {
            glfwPollEvents();
            continue;
        }

        glViewport(0, 0, fbW, fbH);

        p2a::LightRig frameLights = lights;
        frameLights.spotLight.position = camera.position();
        frameLights.spotLight.direction = camera.front();
        applyLightingPreset(frameLights, actions.lightingPreset);

        glClearColor(frameLights.fog.color.r, frameLights.fog.color.g, frameLights.fog.color.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const float aspect = static_cast<float>(fbW) / static_cast<float>(fbH);
        const glm::mat4 view = camera.viewMatrix();
        const glm::mat4 proj = glm::perspective(glm::radians(camera.fovDeg()), aspect, 0.1f, 120.0f);

        litShader.bind();
        litShader.setMat4("uView", view);
        litShader.setMat4("uProjection", proj);
        litShader.setInt("uDebugMode", actions.debugMode);
        p2a::applyLightingUniforms(litShader, frameLights, camera.position());

        for (const auto& item : corridor.items()) {
            litShader.setMat4("uModel", item.model);
            litShader.setMat3("uNormalMatrix", item.normalMatrix);
            bindMaterial(litShader, item.material);

            if (item.mesh == p2a::MeshKind::Sphere) {
                sphereMesh.draw();
            }
            else {
                cubeMesh.draw();
            }
        }

        if (showLightMarkers) {
            lampShader.bind();
            lampShader.setMat4("uView", view);
            lampShader.setMat4("uProjection", proj);
            for (const auto& p : frameLights.pointLights) {
                if (!p.enabled) continue;
                glm::mat4 m = glm::translate(glm::mat4(1.0f), p.position);
                m = glm::scale(m, glm::vec3(0.25f));
                lampShader.setMat4("uModel", m);
                lampShader.setVec3("uColor", p.diffuse);
                sphereMesh.draw();
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}
