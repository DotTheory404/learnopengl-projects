#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <glad/glad.h>
#include <glm/glm.hpp>

namespace gl_common {

    class Shader {
    public:
        Shader() = default;
        Shader(const std::filesystem::path& vertexPath,
            const std::filesystem::path& fragmentPath);
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;

        void bind() const;
        [[nodiscard]] bool isValid() const noexcept { return m_program != 0; }
        [[nodiscard]] GLuint id() const noexcept { return m_program; }

        void setInt(std::string_view name, int value) const;
        void setMat4(std::string_view name, const glm::mat4& value) const;

    private:
        GLuint m_program = 0;

        static GLuint compileStage(GLenum stage, const std::filesystem::path& path);
        [[nodiscard]] GLint uniformLocation(std::string_view name) const;
    };

} // namespace gl_common
