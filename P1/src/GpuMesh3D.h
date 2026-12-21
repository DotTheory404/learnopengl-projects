#pragma once

#include "CubeMesh.h"
#include <glad/glad.h>
#include <cstddef>

namespace p1 {

    class GpuMesh3D {
    public:
        GpuMesh3D() = default;
        explicit GpuMesh3D(const Mesh3D& mesh);
        ~GpuMesh3D();

        GpuMesh3D(const GpuMesh3D&) = delete;
        GpuMesh3D& operator=(const GpuMesh3D&) = delete;

        GpuMesh3D(GpuMesh3D&& other) noexcept;
        GpuMesh3D& operator=(GpuMesh3D&& other) noexcept;

        void upload(const Mesh3D& mesh);
        void reset() noexcept;
        void draw() const;

        [[nodiscard]] bool isValid() const noexcept { return m_vao != 0 && m_indexCount > 0; }

    private:
        GLuint m_vao = 0;
        GLuint m_vbo = 0;
        GLuint m_ebo = 0;
        GLsizei m_indexCount = 0;
    };

} // namespace p1
