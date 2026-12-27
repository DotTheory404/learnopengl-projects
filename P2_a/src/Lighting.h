#pragma once

#include "common/Shader.h"
#include <glm/vec3.hpp>
#include <array>
#include <cmath>
#include <glm/trigonometric.hpp>


namespace p2a {

    constexpr int kMaxPointLights = 4;

    struct DirLight {
        glm::vec3 direction{ -0.45f, -0.85f, -0.25f };
        glm::vec3 ambient{ 0.015f, 0.015f, 0.02f };
        glm::vec3 diffuse{ 0.75f, 0.75f, 0.78f };
        glm::vec3 specular{ 0.65f, 0.65f, 0.70f };
        bool enabled = true;
    };

    struct PointLight {
        glm::vec3 position{ 0.0f, 3.0f, -12.0f };
        glm::vec3 ambient{ 0.02f, 0.02f, 0.03f };
        glm::vec3 diffuse{ 1.4f, 1.4f, 1.45f };
        glm::vec3 specular{ 1.2f, 1.2f, 1.25f };
        float constant = 1.0f;
        float linear = 0.045f;
        float quadratic = 0.0075f;
        bool enabled = true;
    };

    struct SpotLight {
        glm::vec3 position{ 0.0f, 2.5f, 0.0f };
        glm::vec3 direction{ 0.0f, 0.0f, -1.0f };
        float cutOffCos = std::cos(glm::radians(12.5f));
        float outerCutOffCos = std::cos(glm::radians(19.0f));
        glm::vec3 ambient{ 0.0f };
        glm::vec3 diffuse{ 1.1f, 1.1f, 1.15f };
        glm::vec3 specular{ 1.0f, 1.0f, 1.05f };
        float constant = 1.0f;
        float linear = 0.07f;
        float quadratic = 0.017f;
        bool enabled = true;
    };

    struct FogSettings {
        glm::vec3 color{ 0.08f, 0.09f, 0.11f };
        float start = 24.0f;
        float end = 75.0f;
        bool enabled = true;
    };

    struct LightRig {
        DirLight dirLight{};
        std::array<PointLight, kMaxPointLights> pointLights{};
        SpotLight spotLight{};
        FogSettings fog{};
    };

    void applyLightingUniforms(const gl_common::Shader& shader, const LightRig& rig, const glm::vec3& viewPos);

} // namespace p2a
