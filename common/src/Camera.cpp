#include "common/Camera.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/geometric.hpp>

namespace gl_common {

    Camera::Camera(glm::vec3 position, float yawDeg, float pitchDeg, float fovDeg)
        : m_position(position)
        , m_yawDeg(yawDeg)
        , m_pitchDeg(std::clamp(pitchDeg, -89.0f, 89.0f))
        , m_fovDeg(std::clamp(fovDeg, 15.0f, 110.0f)) {
        updateBasis();
    }

    glm::mat4 Camera::viewMatrix() const noexcept {
        return glm::lookAt(m_position, m_position + m_front, m_up);
    }

    void Camera::moveForward(float deltaSeconds, float speed) noexcept {
        m_position += m_front * (speed * deltaSeconds);
    }

    void Camera::moveRight(float deltaSeconds, float speed) noexcept {
        m_position += m_right * (speed * deltaSeconds);
    }

    void Camera::moveUp(float deltaSeconds, float speed) noexcept {
        m_position += m_worldUp * (speed * deltaSeconds);
    }

    void Camera::rotate(float deltaYawDeg, float deltaPitchDeg) noexcept {
        m_yawDeg += deltaYawDeg;
        m_pitchDeg = std::clamp(m_pitchDeg + deltaPitchDeg, -89.0f, 89.0f);
        updateBasis();
    }

    void Camera::setFovDeg(float fovDeg) noexcept {
        m_fovDeg = std::clamp(fovDeg, 15.0f, 110.0f);
    }

    void Camera::updateBasis() noexcept {
        const float yawRad = glm::radians(m_yawDeg);
        const float pitchRad = glm::radians(m_pitchDeg);

        glm::vec3 front{};
        front.x = std::cos(pitchRad) * std::cos(yawRad);
        front.y = std::sin(pitchRad);
        front.z = std::cos(pitchRad) * std::sin(yawRad);

        m_front = glm::normalize(front);
        m_right = glm::normalize(glm::cross(m_front, m_worldUp));
        m_up = glm::normalize(glm::cross(m_right, m_front));
    }

} // namespace gl_common
