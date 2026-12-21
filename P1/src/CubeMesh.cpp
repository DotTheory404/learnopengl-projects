#include "CubeMesh.h"

namespace p1 {

    Mesh3D buildCubeMesh(float halfExtent) {
        const float h = halfExtent;

        Mesh3D mesh;
        mesh.vertices = {
            // Front (+Z)
            { -h, -h,  h, 0.0f, 0.0f },{ h, -h,  h, 1.0f, 0.0f },
            { h,  h,  h, 1.0f, 1.0f },{ -h,  h,  h, 0.0f, 1.0f },
            // Back (-Z)
            { h, -h, -h, 0.0f, 0.0f },{ -h, -h, -h, 1.0f, 0.0f },
            { -h,  h, -h, 1.0f, 1.0f },{ h,  h, -h, 0.0f, 1.0f },
            // Left (-X)
            { -h, -h, -h, 0.0f, 0.0f },{ -h, -h,  h, 1.0f, 0.0f },
            { -h,  h,  h, 1.0f, 1.0f },{ -h,  h, -h, 0.0f, 1.0f },
            // Right (+X)
            { h, -h,  h, 0.0f, 0.0f },{ h, -h, -h, 1.0f, 0.0f },
            { h,  h, -h, 1.0f, 1.0f },{ h,  h,  h, 0.0f, 1.0f },
            // Top (+Y)
            { -h,  h,  h, 0.0f, 0.0f },{ h,  h,  h, 1.0f, 0.0f },
            { h,  h, -h, 1.0f, 1.0f },{ -h,  h, -h, 0.0f, 1.0f },
            // Bottom (-Y)
            { -h, -h, -h, 0.0f, 0.0f },{ h, -h, -h, 1.0f, 0.0f },
            { h, -h,  h, 1.0f, 1.0f },{ -h, -h,  h, 0.0f, 1.0f },
        };

        mesh.indices.reserve(36);
        for (std::uint32_t face = 0; face < 6; ++face) {
            const std::uint32_t base = face * 4;
            mesh.indices.insert(mesh.indices.end(), {
                base + 0, base + 1, base + 2,
                base + 2, base + 3, base + 0
                });
        }

        return mesh;
    }

} // namespace p1
