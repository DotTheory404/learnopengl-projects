#include "common/Shader.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>
#include <cassert>

#include <glm/gtc/type_ptr.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>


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

    std::string fetchInfoLog(GLuint handle, bool isProgram) {
        GLint status = GL_FALSE;
        GLint logLen = 0;

        if (isProgram) {
            glGetProgramiv(handle, GL_LINK_STATUS, &status);
            glGetProgramiv(handle, GL_INFO_LOG_LENGTH, &logLen);
        }
        else {
            glGetShaderiv(handle, GL_COMPILE_STATUS, &status);
            glGetShaderiv(handle, GL_INFO_LOG_LENGTH, &logLen);
        }

        if (status == GL_TRUE) {
            return {};
        }

        std::vector<char> log(static_cast<size_t>(logLen > 1 ? logLen : 1), '\0');
        if (isProgram) {
            glGetProgramInfoLog(handle, logLen, nullptr, log.data());
        }
        else {
            glGetShaderInfoLog(handle, logLen, nullptr, log.data());
        }

        return std::string(log.data());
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

        const std::string log = fetchInfoLog(shader, false);
        if (!log.empty()) {
            std::cerr << "[Shader] Compile error in " << path.string()
                << ":\n" << log << '\n';
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    Shader::Shader(const std::filesystem::path& vertexPath,
        const std::filesystem::path& fragmentPath) {

        m_vertexPath = vertexPath;
        m_fragmentPath = fragmentPath;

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

        const std::string log = fetchInfoLog(program, true);
        if (!log.empty()) {
            std::cerr << "[Shader] Link error:\n" << log << '\n';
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
        : m_vertexPath(std::move(other.m_vertexPath))
        , m_fragmentPath(std::move(other.m_fragmentPath))
        , m_program(std::exchange(other.m_program, 0))
        , m_uniformCache(std::move(other.m_uniformCache))
        , m_warnedUniforms(std::move(other.m_warnedUniforms)) {
        other.m_uniformCache.clear();
        other.m_warnedUniforms.clear();
    }

    Shader& Shader::operator=(Shader&& other) noexcept {
        if (this != &other) {
            if (m_program != 0) {
                glDeleteProgram(m_program);
            }
            m_vertexPath = std::move(other.m_vertexPath);
            m_fragmentPath = std::move(other.m_fragmentPath);
            m_program = std::exchange(other.m_program, 0);
            m_uniformCache = std::move(other.m_uniformCache);
            m_warnedUniforms = std::move(other.m_warnedUniforms);
            other.m_warnedUniforms.clear();
            other.m_uniformCache.clear();
        }
        return *this;
    }


    void Shader::bind() const {
        assert(m_program != 0 && "Attempted to bind an invalid Shader program");
        if (m_program == 0) {
            return;
        }
        glUseProgram(m_program);
    }

    GLint Shader::uniformLocation(std::string_view name) const {
        if (m_program == 0) {
            return -1;
        }

        const std::string key(name);
        if (const auto it = m_uniformCache.find(key); it != m_uniformCache.end()) {
            return it->second;
        }

        const GLint loc = glGetUniformLocation(m_program, key.c_str());
        m_uniformCache.emplace(key, loc);

        if (loc == -1 && m_warnedUniforms.insert(key).second) {
            std::cerr << "[Shader] Warning: uniform '" << key << "' not found or inactive\n";
        }
        return loc;
    }

    bool Shader::reload() {
        if (m_vertexPath.empty() || m_fragmentPath.empty()) {
            std::cerr << "[Shader] Cannot reload: source paths are empty.\n";
            return false;
        }

        Shader rebuilt(m_vertexPath, m_fragmentPath);
        if (!rebuilt.isValid()) {
            std::cerr << "[Shader] Reload failed; keeping previous program.\n";
            return false;
        }

        *this = std::move(rebuilt);
        return true;
    }

    void Shader::setFloat(std::string_view name, float value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniform1f(m_program, loc, value);
        }
    }

    void Shader::setVec3(std::string_view name, const glm::vec3& value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniform3fv(m_program, loc, 1, glm::value_ptr(value));
        }
    }

    void Shader::setVec4(std::string_view name, const glm::vec4& value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniform4fv(m_program, loc, 1, glm::value_ptr(value));
        }
    }

    void Shader::setInt(std::string_view name, int value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniform1i(m_program, loc, value);
        }
    }

    void Shader::setMat4(std::string_view name, const glm::mat4& value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniformMatrix4fv(m_program, loc, 1, GL_FALSE, glm::value_ptr(value));
        }
    }

    void Shader::setMat3(std::string_view name, const glm::mat3& value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniformMatrix3fv(m_program, loc, 1, GL_FALSE, glm::value_ptr(value));
        }
    }

    void Shader::setVec2(std::string_view name, const glm::vec2& value) const {
        const GLint loc = uniformLocation(name);
        if (loc != -1) {
            glProgramUniform2f(m_program, loc, value.x, value.y);
        }
    }


} // namespace gl_common
