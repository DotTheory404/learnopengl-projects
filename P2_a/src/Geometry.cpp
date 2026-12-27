#include "Geometry.h"

#include <cmath>

namespace p2a {

    MeshData buildLitCubeMesh(float halfSize) {
        const float h = halfSize;
        MeshData mesh;
        mesh.vertices.reserve(24);
        mesh.indices.reserve(36);

        struct FaceDef {
            glm::vec3 normal;
            glm::vec3 corners[4];
        };

        const FaceDef faces[6] = {
            // +Z (front)
            { { 0.0f, 0.0f, 1.0f },{ { -h, -h, h },{ h, -h, h },{ h, h, h },{ -h, h, h } } },
            // -Z (back)
            { { 0.0f, 0.0f, -1.0f },{ { h, -h, -h },{ -h, -h, -h },{ -h, h, -h },{ h, h, -h } } },
            // -X (left)
            { { -1.0f, 0.0f, 0.0f },{ { -h, -h, -h },{ -h, -h, h },{ -h, h, h },{ -h, h, -h } } },
            // +X (right)
            { { 1.0f, 0.0f, 0.0f },{ { h, -h, h },{ h, -h, -h },{ h, h, -h },{ h, h, h } } },
            // +Y (top)
            { { 0.0f, 1.0f, 0.0f },{ { -h, h, h },{ h, h, h },{ h, h, -h },{ -h, h, -h } } },
            // -Y (bottom)
            { { 0.0f, -1.0f, 0.0f },{ { -h, -h, -h },{ h, -h, -h },{ h, -h, h },{ -h, -h, h } } },
        };

        const glm::vec2 uvs[4] = {
            { 0.0f, 0.0f },{ 1.0f, 0.0f },{ 1.0f, 1.0f },{ 0.0f, 1.0f }
        };

        for (int f = 0; f < 6; ++f) {
            const std::uint32_t base = static_cast<std::uint32_t>(mesh.vertices.size());
            for (int i = 0; i < 4; ++i) {
                mesh.vertices.push_back(Vertex{
                    .position = faces[f].corners[i],
                    .normal = faces[f].normal,
                    .texCoord = uvs[i]
                    });
            }
            mesh.indices.push_back(base + 0);
            mesh.indices.push_back(base + 1);
            mesh.indices.push_back(base + 2);
            mesh.indices.push_back(base + 0);
            mesh.indices.push_back(base + 2);
            mesh.indices.push_back(base + 3);
        }

        return mesh;
    }

    MeshData buildSphereMesh(float radius, int sectors, int stacks) {
        MeshData mesh;
        constexpr float kPi = 3.14159265358979323846f;

        for (int i = 0; i <= stacks; ++i) {
            const float v = static_cast<float>(i) / static_cast<float>(stacks);
            const float phi = v * kPi;
            const float y = std::cos(phi);
            const float sinPhi = std::sin(phi);

            for (int j = 0; j <= sectors; ++j) {
                const float u = static_cast<float>(j) / static_cast<float>(sectors);
                const float theta = u * 2.0f * kPi;
                const float x = sinPhi * std::cos(theta);
                const float z = sinPhi * std::sin(theta);

                const glm::vec3 n{ x, y, z };
                mesh.vertices.push_back(Vertex{
                    .position = n * radius,
                    .normal = n,
                    .texCoord = { u, 1.0f - v }
                    });
            }
        }

        const int stride = sectors + 1;
        for (int i = 0; i < stacks; ++i) {
            for (int j = 0; j < sectors; ++j) {
                const std::uint32_t k1 = static_cast<std::uint32_t>(i * stride + j);
                const std::uint32_t k2 = k1 + static_cast<std::uint32_t>(stride);

                mesh.indices.push_back(k1);
                mesh.indices.push_back(k2);
                mesh.indices.push_back(k1 + 1);

                mesh.indices.push_back(k1 + 1);
                mesh.indices.push_back(k2);
                mesh.indices.push_back(k2 + 1);
            }
        }

        return mesh;
    }

} // namespace p2a
