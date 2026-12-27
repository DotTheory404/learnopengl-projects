#pragma once

#include "Geometry.h"
#include <glad/glad.h>
#include <cstdint>

namespace p2a {

    class GpuMesh {
    public:
        GpuMesh() = default;
        explicit GpuMesh(const MeshData& mesh);
        ~GpuMesh();

        GpuMesh(const GpuMesh&) = delete;
        GpuMesh& operator=(const GpuMesh&) = delete;

        GpuMesh(GpuMesh&& other) noexcept;
        GpuMesh& operator=(GpuMesh&& other) noexcept;

        bool isValid() const { return m_vao != 0 && m_indexCount > 0; }
        void draw() const;

    private:
        void destroy();

        GLuint m_vao = 0;
        GLuint m_vbo = 0;
        GLuint m_ebo = 0;
        GLsizei m_indexCount = 0;
    };

} // namespace p2a
