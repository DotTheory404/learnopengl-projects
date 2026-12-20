#include "StarMesh.h"

#include <cmath>
#include <numbers>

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

} // namespace p0
