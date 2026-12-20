#include "GpuMesh.h"

#include <cassert>
#include <cstddef>
#include <utility>

namespace p0 {

    GpuMesh::GpuMesh(const StarMesh& mesh) {
        upload(mesh);
    }

    GpuMesh::~GpuMesh() {
        reset();
    }

    GpuMesh::GpuMesh(GpuMesh&& other) noexcept
        : m_vao(std::exchange(other.m_vao, 0))
        , m_vbo(std::exchange(other.m_vbo, 0))
        , m_ebo(std::exchange(other.m_ebo, 0))
        , m_indexCount(std::exchange(other.m_indexCount, 0)) {
    }

    GpuMesh& GpuMesh::operator=(GpuMesh&& other) noexcept {
        if (this != &other) {
            reset();
            m_vao = std::exchange(other.m_vao, 0);
            m_vbo = std::exchange(other.m_vbo, 0);
            m_ebo = std::exchange(other.m_ebo, 0);
            m_indexCount = std::exchange(other.m_indexCount, 0);
        }
        return *this;
    }

    void GpuMesh::reset() noexcept {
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

    void GpuMesh::upload(const StarMesh& mesh) {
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
            static_cast<GLsizeiptr>(mesh.vertices.size() * sizeof(Vertex2D)),
            mesh.vertices.data(),
            GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(mesh.indices.size() * sizeof(unsigned int)),
            mesh.indices.data(),
            GL_STATIC_DRAW);

        constexpr GLsizei stride = sizeof(Vertex2D);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<void*>(offsetof(Vertex2D, x)));
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<void*>(offsetof(Vertex2D, u)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
        m_indexCount = static_cast<GLsizei>(mesh.indices.size());
    }

    void GpuMesh::draw() const {
        assert(isValid() && "Attempted to draw an invalid GpuMesh");
        if (!isValid()) {
            return;
        }
        glBindVertexArray(m_vao);
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    }

} // namespace p0
