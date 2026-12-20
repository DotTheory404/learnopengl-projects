#pragma once

#include <vector>

namespace p0 {

    struct Vertex2D {
        float x;
        float y;
        float u;
        float v;
    };

    struct StarMesh {
        std::vector<Vertex2D> vertices;
        std::vector<unsigned int> indices;
    };

    StarMesh buildStarMesh(float outerRadius, float innerRadius);
    StarMesh buildCircleMesh(float radius, int segments = 48);

} // namespace p0
