#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <vector>

namespace p1 {

    struct HouseBlockInstance {
        glm::mat4 model{ 1.0f };
        glm::vec4 tint{ 1.0f, 1.0f, 1.0f, 1.0f };
    };

    struct HouseLayoutConfig {
        int gridSize = 5;            
        float cubeSize = 1.0f;       
        float gap = 0.06f;           
        float spinAmplitude = 0.08f; 
    };

    [[nodiscard]] std::vector<HouseBlockInstance> buildHouseInstances(
        const HouseLayoutConfig& config,
        float elapsedSeconds
    );

} // namespace p1
