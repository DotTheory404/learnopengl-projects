#pragma once

#include <glm/vec3.hpp>

namespace p2a {

    struct Material {
        glm::vec3 baseColor{ 0.72f, 0.72f, 0.75f };
        float ambientScale = 0.25f;
        float diffuseScale = 1.0f;
        float specularStrength = 0.5f;
        float shininess = 32.0f;
    };

} // namespace p2a
