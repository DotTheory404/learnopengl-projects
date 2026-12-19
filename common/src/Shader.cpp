#include "common/Shader.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>

namespace {

    std::string readTextFile(const std::filesystem::path& path) {
        if (!std::filesystem::exists(path)) {
            std::cerr << "[Shader] File not found: " << path.string() << '\n';
            return {};
        }

        std::ifstream file(path, std::ios::in | std::ios::binary);
        if (!file) {
            std::cerr << "[Shader] Failed to open file: " << path.string() << '\n';
            return {};
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

} // namespace

namespace gl_common {

    GLuint Shader::compileStage(GLenum stage, const std::filesystem::path& path) {
        const std::string source = readTextFile(path);
        if (source.empty()) {
            return 0;
        }

        const GLuint shader = glCreateShader(stage);
        const char* srcPtr = source.c_str();
        glShaderSource(shader, 1, &srcPtr, nullptr);
        glCompileShader(shader);

        GLint ok = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
        if (ok == GL_FALSE) {
            GLint logLen = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLen);
            std::vector<char> log(static_cast<size_t>(logLen > 1 ? logLen : 1), '\0');
            glGetShaderInfoLog(shader, logLen, nullptr, log.data());

            std::cerr << "[Shader] Compile error in " << path.string()
                << ":\n" << log.data() << '\n';
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    Shader::Shader(const std::filesystem::path& vertexPath,
        const std::filesystem::path& fragmentPath) {
        const GLuint vs = compileStage(GL_VERTEX_SHADER, vertexPath);
        const GLuint fs = compileStage(GL_FRAGMENT_SHADER, fragmentPath);
        if (vs == 0 || fs == 0) {
            if (vs != 0) glDeleteShader(vs);
            if (fs != 0) glDeleteShader(fs);
            return;
        }

        const GLuint program = glCreateProgram();
        glAttachShader(program, vs);
        glAttachShader(program, fs);
        glLinkProgram(program);

        glDetachShader(program, vs);
        glDetachShader(program, fs);
        glDeleteShader(vs);
        glDeleteShader(fs);

        GLint ok = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (ok == GL_FALSE) {
            GLint logLen = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLen);
            std::vector<char> log(static_cast<size_t>(logLen > 1 ? logLen : 1), '\0');
            glGetProgramInfoLog(program, logLen, nullptr, log.data());

            std::cerr << "[Shader] Link error:\n" << log.data() << '\n';
            glDeleteProgram(program);
            return;
        }

        m_program = program;
    }

    Shader::~Shader() {
        if (m_program != 0) {
            glDeleteProgram(m_program);
        }
    }

    Shader::Shader(Shader&& other) noexcept
        : m_program(std::exchange(other.m_program, 0)) {
    }

    Shader& Shader::operator=(Shader&& other) noexcept {
        if (this != &other) {
            if (m_program != 0) {
                glDeleteProgram(m_program);
            }
            m_program = std::exchange(other.m_program, 0);
        }
        return *this;
    }

    void Shader::bind() const {
        glUseProgram(m_program);
    }

    GLint Shader::uniformLocation(std::string_view name) const {
        const std::string key(name);
        return glGetUniformLocation(m_program, key.c_str());
    }

    void Shader::setInt(std::string_view name, int value) const {
        glUniform1i(uniformLocation(name), value);
    }

    void Shader::setMat4(std::string_view name, const glm::mat4& value) const {
        glUniformMatrix4fv(uniformLocation(name), 1, GL_FALSE, &value[0][0]);
    }

} // namespace gl_common
