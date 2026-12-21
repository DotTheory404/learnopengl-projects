#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace gl_common {

    class Camera {
    public:
        Camera(glm::vec3 position = { 0.0f, 0.0f, 3.0f },
            float yawDeg = -90.0f,
            float pitchDeg = 0.0f,
            float fovDeg = 60.0f);

        [[nodiscard]] glm::mat4 viewMatrix() const noexcept;

        void moveForward(float deltaSeconds, float speed) noexcept;
        void moveRight(float deltaSeconds, float speed) noexcept;
        void moveUp(float deltaSeconds, float speed) noexcept;

        void rotate(float deltaYawDeg, float deltaPitchDeg) noexcept;

        [[nodiscard]] glm::vec3 position() const noexcept { return m_position; }
        [[nodiscard]] glm::vec3 front() const noexcept { return m_front; }
        [[nodiscard]] glm::vec3 right() const noexcept { return m_right; }
        [[nodiscard]] glm::vec3 up() const noexcept { return m_up; }
        [[nodiscard]] float fovDeg() const noexcept { return m_fovDeg; }

        void setPosition(glm::vec3 position) noexcept { m_position = position; }
        void setFovDeg(float fovDeg) noexcept;

    private:
        void updateBasis() noexcept;

        glm::vec3 m_position{ 0.0f, 0.0f, 3.0f };
        glm::vec3 m_worldUp{ 0.0f, 1.0f, 0.0f };

        glm::vec3 m_front{ 0.0f, 0.0f, -1.0f };
        glm::vec3 m_right{ 1.0f, 0.0f, 0.0f };
        glm::vec3 m_up{ 0.0f, 1.0f, 0.0f };

        float m_yawDeg = -90.0f;
        float m_pitchDeg = 0.0f;
        float m_fovDeg = 60.0f;
    };

} // namespace gl_common
