#include "GpuMesh3D.h"

#include <cassert>
#include <utility>

namespace p1 {

    GpuMesh3D::GpuMesh3D(const Mesh3D& mesh) {
        upload(mesh);
    }

    GpuMesh3D::~GpuMesh3D() {
        reset();
    }

    GpuMesh3D::GpuMesh3D(GpuMesh3D&& other) noexcept
        : m_vao(std::exchange(other.m_vao, 0))
        , m_vbo(std::exchange(other.m_vbo, 0))
        , m_ebo(std::exchange(other.m_ebo, 0))
        , m_indexCount(std::exchange(other.m_indexCount, 0)) {
    }

    GpuMesh3D& GpuMesh3D::operator=(GpuMesh3D&& other) noexcept {
        if (this != &other) {
            reset();
            m_vao = std::exchange(other.m_vao, 0);
            m_vbo = std::exchange(other.m_vbo, 0);
            m_ebo = std::exchange(other.m_ebo, 0);
            m_indexCount = std::exchange(other.m_indexCount, 0);
        }
        return *this;
    }

    void GpuMesh3D::upload(const Mesh3D& mesh) {
        reset();
        if (mesh.vertices.empty() || mesh.indices.empty()) {
            return;
        }

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);

        glBindVertexArray(m_vao);

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(mesh.vertices.size() * sizeof(Vertex3D)),
            mesh.vertices.data(),
            GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(mesh.indices.size() * sizeof(std::uint32_t)),
            mesh.indices.data(),
            GL_STATIC_DRAW);

        // location 0: vec3 position
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3D),
            reinterpret_cast<const void*>(offsetof(Vertex3D, x)));

        // location 1: vec2 uv
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3D),
            reinterpret_cast<const void*>(offsetof(Vertex3D, u)));

        glBindVertexArray(0);
        m_indexCount = static_cast<GLsizei>(mesh.indices.size());
    }

    void GpuMesh3D::reset() noexcept {
        if (m_ebo != 0) {
            glDeleteBuffers(1, &m_ebo);
            m_ebo = 0;
        }
        if (m_vbo != 0) {
            glDeleteBuffers(1, &m_vbo);
            m_vbo = 0;
        }
        if (m_vao != 0) {
            glDeleteVertexArrays(1, &m_vao);
            m_vao = 0;
        }
        m_indexCount = 0;
    }

    void GpuMesh3D::draw() const {
        assert(isValid() && "Attempted to draw an invalid GpuMesh3D");
        if (!isValid()) {
            return;
        }
        glBindVertexArray(m_vao);
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }

} // namespace p1
