#include "common/Debug.h"
#include <glad/glad.h>
#include <iostream>

namespace {
    void APIENTRY openglDebugCallback(GLenum source,
        GLenum type,
        unsigned int id,
        GLenum severity,
        GLsizei,
        const char* message,
        const void*) {
        if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) {
            return;
        }

        std::cerr << "[GL DEBUG id=" << id << "] " << message << '\n';
        if (severity == GL_DEBUG_SEVERITY_HIGH) {
            std::cerr << "  (source=" << source << ", type=" << type << ")\n";
        }
    }
} // namespace

namespace gl_common {
    void initOpenGLDebug() {
        GLint flags = 0;
        glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
        if ((flags & GL_CONTEXT_FLAG_DEBUG_BIT) == 0) {
            std::cerr << "[GL DEBUG] Debug context flag is not active.\n";
            return;
        }

        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(openglDebugCallback, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    }
} // namespace gl_common
