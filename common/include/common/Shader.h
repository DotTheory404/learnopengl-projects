#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

#include <glad/glad.h>
#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>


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
        bool reload();

        [[nodiscard]] bool isValid() const noexcept { return m_program != 0; }
        [[nodiscard]] GLuint id() const noexcept { return m_program; }

        void setInt(std::string_view name, int value) const;
        void setFloat(std::string_view name, float value) const;
        void setVec3(std::string_view name, const glm::vec3& value) const;
        void setVec4(std::string_view name, const glm::vec4& value) const;
        void setMat4(std::string_view name, const glm::mat4& value) const;
        void setMat3(std::string_view name, const glm::mat3& value) const;
        void setVec2(std::string_view name, const glm::vec2& value) const;


    private:
        struct TransparentStringHash {
            using is_transparent = void;
            [[nodiscard]] size_t operator()(std::string_view sv) const noexcept {
                return std::hash<std::string_view>{}(sv);
            }
            [[nodiscard]] size_t operator()(const std::string& s) const noexcept {
                return std::hash<std::string_view>{}(s);
            }
        };

        std::filesystem::path m_vertexPath;
        std::filesystem::path m_fragmentPath;
        mutable std::unordered_set<std::string> m_warnedUniforms;

        GLuint m_program = 0;
        mutable std::unordered_map<std::string, GLint, TransparentStringHash, std::equal_to<>> m_uniformCache;

        static GLuint compileStage(GLenum stage, const std::filesystem::path& path);
        [[nodiscard]] GLint uniformLocation(std::string_view name) const;
    };

} // namespace gl_common
