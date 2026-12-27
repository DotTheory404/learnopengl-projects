#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <cstdint>
#include <vector>

namespace p2a {

    struct Vertex {
        glm::vec3 position{ 0.0f };
        glm::vec3 normal{ 0.0f, 1.0f, 0.0f };
        glm::vec2 texCoord{ 0.0f };
    };

    struct MeshData {
        std::vector<Vertex> vertices;
        std::vector<std::uint32_t> indices;
    };

    MeshData buildLitCubeMesh(float halfSize = 0.5f);
    MeshData buildSphereMesh(float radius = 0.5f, int sectors = 24, int stacks = 16);

} // namespace p2a
