#include "common/Debug.h"

#include <glad/glad.h>

#include <iostream>
#include <string_view>

#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__has_builtin)
#if __has_builtin(__builtin_debugtrap)
#define GL_DEBUG_HAS_BUILTIN_TRAP 1
#endif
#endif

namespace {

    [[nodiscard]] std::string_view sourceToString(GLenum source) noexcept {
        switch (source) {
        case GL_DEBUG_SOURCE_API:             return "API";
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   return "WINDOW_SYSTEM";
        case GL_DEBUG_SOURCE_SHADER_COMPILER: return "SHADER_COMPILER";
        case GL_DEBUG_SOURCE_THIRD_PARTY:     return "THIRD_PARTY";
        case GL_DEBUG_SOURCE_APPLICATION:     return "APPLICATION";
        case GL_DEBUG_SOURCE_OTHER:           return "OTHER";
        default:                              return "UNKNOWN";
        }
    }

    [[nodiscard]] std::string_view typeToString(GLenum type) noexcept {
        switch (type) {
        case GL_DEBUG_TYPE_ERROR:               return "ERROR";
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: return "DEPRECATED_BEHAVIOR";
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  return "UNDEFINED_BEHAVIOR";
        case GL_DEBUG_TYPE_PORTABILITY:         return "PORTABILITY";
        case GL_DEBUG_TYPE_PERFORMANCE:         return "PERFORMANCE";
        case GL_DEBUG_TYPE_MARKER:              return "MARKER";
        case GL_DEBUG_TYPE_PUSH_GROUP:          return "PUSH_GROUP";
        case GL_DEBUG_TYPE_POP_GROUP:           return "POP_GROUP";
        case GL_DEBUG_TYPE_OTHER:               return "OTHER";
        default:                                return "UNKNOWN";
        }
    }

    [[nodiscard]] std::string_view severityToString(GLenum severity) noexcept {
        switch (severity) {
        case GL_DEBUG_SEVERITY_HIGH:         return "HIGH";
        case GL_DEBUG_SEVERITY_MEDIUM:       return "MEDIUM";
        case GL_DEBUG_SEVERITY_LOW:          return "LOW";
        case GL_DEBUG_SEVERITY_NOTIFICATION: return "NOTIFICATION";
        default:                             return "UNKNOWN";
        }
    }

    void triggerDebuggerBreak() noexcept {
#if defined(_MSC_VER)
        __debugbreak();
#elif defined(GL_DEBUG_HAS_BUILTIN_TRAP)
        __builtin_debugtrap();
#elif defined(__GNUC__) || defined(__clang__)
        __builtin_trap();
#endif
    }

    void APIENTRY openglDebugCallback(GLenum source,
        GLenum type,
        unsigned int id,
        GLenum severity,
        GLsizei length,
        const char* message,
        const void* userParam) {
        const auto* config = static_cast<const gl_common::DebugConfig*>(userParam);
        const bool logNotifications = config != nullptr && config->logNotifications;
        const bool breakOnHigh = config != nullptr && config->breakOnHighSeverity;

        if (severity == GL_DEBUG_SEVERITY_NOTIFICATION && !logNotifications) {
            return;
        }

        const std::string_view text =
            (message != nullptr && length > 0)
            ? std::string_view(message, static_cast<size_t>(length))
            : std::string_view(message != nullptr ? message : "");

        std::cerr << "[GL DEBUG][" << severityToString(severity) << "]"
            << "[" << sourceToString(source) << "/" << typeToString(type) << "]"
            << " id=" << id << ": " << text << '\n';

        if (severity == GL_DEBUG_SEVERITY_HIGH && breakOnHigh) {
            triggerDebuggerBreak();
        }
    }

} // namespace

namespace gl_common {

    void initOpenGLDebug(const DebugConfig& config) {
#ifdef NDEBUG
        (void)config;
        return;
#else
        GLint flags = 0;
        glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
        if ((flags & GL_CONTEXT_FLAG_DEBUG_BIT) == 0) {
            std::cerr << "[GL DEBUG] Debug context flag is not active.\n";
            return;
        }
        static DebugConfig activeConfig = config;
        activeConfig = config;

        glEnable(GL_DEBUG_OUTPUT);
        if (activeConfig.synchronous) {
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        }
        else {
            glDisable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        }

        glDebugMessageCallback(openglDebugCallback, &activeConfig);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);

        if (!activeConfig.logNotifications) {
            glDebugMessageControl(GL_DONT_CARE,
                GL_DONT_CARE,
                GL_DEBUG_SEVERITY_NOTIFICATION,
                0,
                nullptr,
                GL_FALSE);
        }
#endif
    }

} // namespace gl_common
