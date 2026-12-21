#include "common/Texture2D.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <cassert>
#include <iostream>
#include <utility>

namespace gl_common {

    Texture2D::Texture2D(const std::filesystem::path& path, bool flipVertically, bool srgb) {
        if (!std::filesystem::exists(path)) {
            std::cerr << "[Texture] File not found: " << path.string() << '\n';
            return;
        }

        stbi_set_flip_vertically_on_load(flipVertically ? 1 : 0);

        int width = 0;
        int height = 0;
        int channels = 0;
        unsigned char* pixels = stbi_load(path.string().c_str(), &width, &height, &channels, 0);
        if (!pixels) {
            std::cerr << "[Texture] Failed to decode image: " << path.string() << '\n';
            return;
        }

        GLenum internalFormat = GL_RGB8;
        GLenum dataFormat = GL_RGB;
        if (channels == 1) {
            internalFormat = GL_R8;
            dataFormat = GL_RED;
        }
        else if (channels == 3) {
            internalFormat = (srgb) ? GL_SRGB8 : GL_RGB8;
            dataFormat = GL_RGB;
        }
        else if (channels == 4) {
            internalFormat = (srgb) ? GL_SRGB8_ALPHA8 : GL_RGBA8;
            dataFormat = GL_RGBA;
        }
        else {
            std::cerr << "[Texture] Unsupported channel count (" << channels << ") in "
                << path.string() << '\n';
            stbi_image_free(pixels);
            return;
        }

        GLuint texture = 0;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D,
            0,
            static_cast<GLint>(internalFormat),
            width,
            height,
            0,
            dataFormat,
            GL_UNSIGNED_BYTE,
            pixels);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
        stbi_image_free(pixels);

        m_texture = texture;
        m_width = width;
        m_height = height;
        m_channels = channels;
    }

    Texture2D::~Texture2D() {
        if (m_texture != 0) {
            glDeleteTextures(1, &m_texture);
        }
    }

    Texture2D::Texture2D(Texture2D&& other) noexcept
        : m_texture(std::exchange(other.m_texture, 0))
        , m_width(std::exchange(other.m_width, 0))
        , m_height(std::exchange(other.m_height, 0))
        , m_channels(std::exchange(other.m_channels, 0)) {
    }

    Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
        if (this != &other) {
            if (m_texture != 0) {
                glDeleteTextures(1, &m_texture);
            }
            m_texture = std::exchange(other.m_texture, 0);
            m_width = std::exchange(other.m_width, 0);
            m_height = std::exchange(other.m_height, 0);
            m_channels = std::exchange(other.m_channels, 0);
        }
        return *this;
    }

    void Texture2D::bind(GLuint unit) const {
        assert(m_texture != 0 && "Attempted to bind an invalid Texture2D");
        if (m_texture == 0) {
            return;
        }
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, m_texture);
    }

} // namespace gl_common
