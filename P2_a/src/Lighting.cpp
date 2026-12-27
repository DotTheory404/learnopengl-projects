#include "Lighting.h"

#include <glm/geometric.hpp>
#include <string>

namespace p2a {

    void applyLightingUniforms(const gl_common::Shader& shader, const LightRig& rig, const glm::vec3& viewPos) {
        shader.bind();
        shader.setVec3("uViewPos", viewPos);

        // Directional light
        const glm::vec3 dir = glm::length(rig.dirLight.direction) > 1e-5f
            ? glm::normalize(rig.dirLight.direction)
            : glm::vec3{ 0.0f, -1.0f, 0.0f };
        shader.setInt("uDirLight.enabled", rig.dirLight.enabled ? 1 : 0);
        shader.setVec3("uDirLight.direction", dir);
        shader.setVec3("uDirLight.ambient", rig.dirLight.ambient);
        shader.setVec3("uDirLight.diffuse", rig.dirLight.diffuse);
        shader.setVec3("uDirLight.specular", rig.dirLight.specular);

        // Point lights
        for (int i = 0; i < kMaxPointLights; ++i) {
            const auto& p = rig.pointLights[static_cast<std::size_t>(i)];
            const std::string base = "uPointLights[" + std::to_string(i) + "]";
            shader.setInt((base + ".enabled").c_str(), p.enabled ? 1 : 0);
            shader.setVec3((base + ".position").c_str(), p.position);
            shader.setVec3((base + ".ambient").c_str(), p.ambient);
            shader.setVec3((base + ".diffuse").c_str(), p.diffuse);
            shader.setVec3((base + ".specular").c_str(), p.specular);
            shader.setFloat((base + ".constant").c_str(), p.constant);
            shader.setFloat((base + ".linear").c_str(), p.linear);
            shader.setFloat((base + ".quadratic").c_str(), p.quadratic);
        }

        // Spot light
        const glm::vec3 spotDir = glm::length(rig.spotLight.direction) > 1e-5f
            ? glm::normalize(rig.spotLight.direction)
            : glm::vec3{ 0.0f, 0.0f, -1.0f };
        shader.setInt("uSpotLight.enabled", rig.spotLight.enabled ? 1 : 0);
        shader.setVec3("uSpotLight.position", rig.spotLight.position);
        shader.setVec3("uSpotLight.direction", spotDir);
        shader.setFloat("uSpotLight.cutOffCos", rig.spotLight.cutOffCos);
        shader.setFloat("uSpotLight.outerCutOffCos", rig.spotLight.outerCutOffCos);
        shader.setVec3("uSpotLight.ambient", rig.spotLight.ambient);
        shader.setVec3("uSpotLight.diffuse", rig.spotLight.diffuse);
        shader.setVec3("uSpotLight.specular", rig.spotLight.specular);
        shader.setFloat("uSpotLight.constant", rig.spotLight.constant);
        shader.setFloat("uSpotLight.linear", rig.spotLight.linear);
        shader.setFloat("uSpotLight.quadratic", rig.spotLight.quadratic);

        // Fog
        shader.setInt("uFog.enabled", rig.fog.enabled ? 1 : 0);
        shader.setVec3("uFog.color", rig.fog.color);
        shader.setFloat("uFog.start", rig.fog.start);
        shader.setFloat("uFog.end", rig.fog.end);
    }

} // namespace p2a
