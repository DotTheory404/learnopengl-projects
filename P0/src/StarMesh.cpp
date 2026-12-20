#include "StarMesh.h"

#include <cmath>
#include <numbers>
#include <glm/gtc/constants.hpp>

namespace p0 {

    StarMesh buildStarMesh(float outerRadius, float innerRadius) {
        constexpr int points = 5;
        constexpr int ringCount = points * 2;
        constexpr float startAngle = std::numbers::pi_v<float> / 2.0f;
        constexpr float step = std::numbers::pi_v<float> / static_cast<float>(points);

        StarMesh mesh;
        mesh.vertices.reserve(1 + ringCount);
        mesh.indices.reserve(ringCount * 3);

        mesh.vertices.push_back({ 0.0f, 0.0f, 0.5f, 0.5f });

        for (int i = 0; i < ringCount; ++i) {
            const float angle = startAngle + step * static_cast<float>(i);
            const float r = (i % 2 == 0) ? outerRadius : innerRadius;
            const float x = r * std::cos(angle);
            const float y = r * std::sin(angle);

            const float u = 0.5f + 0.5f * x;
            const float v = 0.5f + 0.5f * y;

            mesh.vertices.push_back({ x, y, u, v });
        }

        for (int i = 0; i < ringCount; ++i) {
            const unsigned int curr = static_cast<unsigned int>(1 + i);
            const unsigned int next = static_cast<unsigned int>(1 + ((i + 1) % ringCount));

            mesh.indices.push_back(0);
            mesh.indices.push_back(next);
            mesh.indices.push_back(curr);
        }

        return mesh;
    }

    StarMesh buildCircleMesh(float radius, int segments) {
        StarMesh mesh;
        mesh.vertices.reserve(static_cast<size_t>(segments) + 2);
        mesh.indices.reserve(static_cast<size_t>(segments) * 3);

        mesh.vertices.push_back({ 0.0f, 0.0f, 0.5f, 0.5f });

        constexpr float twoPi = 2.0f * std::numbers::pi_v<float>;
        for (int i = 0; i <= segments; ++i) {
            const float angle = (twoPi * static_cast<float>(i)) / static_cast<float>(segments);
            const float cosA = std::cos(angle);
            const float sinA = std::sin(angle);

            mesh.vertices.push_back({
                cosA * radius,
                sinA * radius,
                (cosA + 1.0f) * 0.5f,
                (sinA + 1.0f) * 0.5f
                });
        }

        for (int i = 1; i <= segments; ++i) {
            mesh.indices.push_back(0);
            mesh.indices.push_back(static_cast<unsigned int>(i));
            mesh.indices.push_back(static_cast<unsigned int>(i + 1));
        }

        return mesh;
    }


} // namespace p0
