#pragma once

#include <cstdint>
#include <vector>

namespace p1 {

    struct Vertex3D {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float u = 0.0f;
        float v = 0.0f;
    };

    struct Mesh3D {
        std::vector<Vertex3D> vertices;
        std::vector<std::uint32_t> indices;
    };

    [[nodiscard]] Mesh3D buildCubeMesh(float halfExtent = 0.5f);

} // namespace p1
