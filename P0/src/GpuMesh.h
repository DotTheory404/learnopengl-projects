#pragma once

#include "StarMesh.h"
#include <glad/glad.h>

namespace p0 {

    class GpuMesh {
    public:
        GpuMesh() = default;
        explicit GpuMesh(const StarMesh& mesh);
        ~GpuMesh();

        GpuMesh(const GpuMesh&) = delete;
        GpuMesh& operator=(const GpuMesh&) = delete;

        GpuMesh(GpuMesh&& other) noexcept;
        GpuMesh& operator=(GpuMesh&& other) noexcept;

        void upload(const StarMesh& mesh);
        void draw() const;
        void reset() noexcept;

        [[nodiscard]] bool isValid() const noexcept { return m_vao != 0 && m_indexCount > 0; }
        [[nodiscard]] GLsizei indexCount() const noexcept { return m_indexCount; }

    private:
        GLuint m_vao = 0;
        GLuint m_vbo = 0;
        GLuint m_ebo = 0;
        GLsizei m_indexCount = 0;
    };

} // namespace p0
