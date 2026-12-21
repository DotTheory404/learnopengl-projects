#include <glad/glad.h>
#include "common/GlfwContext.h"

#include <iostream>
#include <string>
#include <utility>


namespace gl_common {

    GlfwContext::GlfwContext(int width, int height, std::string_view title, bool debugContext) {
        if (!glfwInit()) {
            std::cerr << "[GLFW] Failed to initialize GLFW\n";
            return;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifndef NDEBUG
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, debugContext ? GLFW_TRUE : GLFW_FALSE);
#else
        (void)debugContext;
#endif

        const std::string titleStr(title);
        GLFWwindow* window = glfwCreateWindow(width, height, titleStr.c_str(), nullptr, nullptr);
        if (!window) {
            std::cerr << "[GLFW] Failed to create window\n";
            glfwTerminate();
            return;
        }

        glfwMakeContextCurrent(window);
        glfwSwapInterval(1);

        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
            std::cerr << "[GLAD] Failed to initialize GLAD\n";
            glfwDestroyWindow(window);
            glfwTerminate();
            return;
        }

        m_window = window;
    }

    GlfwContext::~GlfwContext() {
        reset();
    }

    GlfwContext::GlfwContext(GlfwContext&& other) noexcept
        : m_window(std::exchange(other.m_window, nullptr)) {
    }

    GlfwContext& GlfwContext::operator=(GlfwContext&& other) noexcept {
        if (this != &other) {
            reset();
            m_window = std::exchange(other.m_window, nullptr);
        }
        return *this;
    }

    void GlfwContext::reset() noexcept {
        if (m_window != nullptr) {
            glfwDestroyWindow(m_window);
            m_window = nullptr;
            glfwTerminate();
        }
    }

} // namespace gl_common
