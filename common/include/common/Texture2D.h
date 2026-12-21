#pragma once

#include <filesystem>
#include <glad/glad.h>

namespace gl_common {

    class Texture2D {
    public:
        Texture2D() = default;
        explicit Texture2D(const std::filesystem::path& path, bool flipVertically = true, bool srgb = true);
        ~Texture2D();

        Texture2D(const Texture2D&) = delete;
        Texture2D& operator=(const Texture2D&) = delete;

        Texture2D(Texture2D&& other) noexcept;
        Texture2D& operator=(Texture2D&& other) noexcept;

        void bind(GLuint unit = 0) const;

        [[nodiscard]] bool isValid() const noexcept { return m_texture != 0; }
        [[nodiscard]] GLuint id() const noexcept { return m_texture; }
        [[nodiscard]] int width() const noexcept { return m_width; }
        [[nodiscard]] int height() const noexcept { return m_height; }
        [[nodiscard]] int channels() const noexcept { return m_channels; }

    private:
        GLuint m_texture = 0;
        int m_width = 0;
        int m_height = 0;
        int m_channels = 0;
    };

} // namespace gl_common
