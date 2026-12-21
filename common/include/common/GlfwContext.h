#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string_view>

namespace gl_common {

    class GlfwContext {
    public:
        GlfwContext(int width, int height, std::string_view title, bool debugContext = true);
        ~GlfwContext();

        GlfwContext(const GlfwContext&) = delete;
        GlfwContext& operator=(const GlfwContext&) = delete;

        GlfwContext(GlfwContext&& other) noexcept;
        GlfwContext& operator=(GlfwContext&& other) noexcept;

        void reset() noexcept;

        [[nodiscard]] bool isValid() const noexcept { return m_window != nullptr; }
        [[nodiscard]] GLFWwindow* window() const noexcept { return m_window; }

    private:
        GLFWwindow* m_window = nullptr;
    };

} // namespace gl_common
