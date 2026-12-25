#include <glad/glad.h>

#include "InputRig.h"
#include <algorithm>
#include <cmath>

namespace p1 {

    InputRig::InputRig(gl_common::Camera& camera, CameraControlSettings settings)
        : m_camera(camera)
        , m_settings(settings) {
    }

    void InputRig::attach(GLFWwindow* window) {
        glfwSetWindowUserPointer(window, this);
        glfwSetFramebufferSizeCallback(window, onFramebufferResize);
        glfwSetCursorPosCallback(window, onCursorMove);

        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        if (width > 0 && height > 0) {
            glViewport(0, 0, width, height);
        }

        setCameraMode(window, m_cameraModeActive);
    }

    void InputRig::setCameraMode(GLFWwindow* window, bool active) {
        m_cameraModeActive = active;
        m_firstMouseSample = true;
        glfwSetInputMode(
            window,
            GLFW_CURSOR,
            m_cameraModeActive ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL
        );
    }

    void InputRig::update(GLFWwindow* window, double currentTimeSeconds, bool& reloadRequested) {
        reloadRequested = false;

        if (!m_hasPreviousTime) {
            m_previousTimeSeconds = currentTimeSeconds;
            m_hasPreviousTime = true;
        }

        const float deltaSeconds = std::min(
            static_cast<float>(currentTimeSeconds - m_previousTimeSeconds),
            m_settings.maxDeltaSeconds
        );
        m_previousTimeSeconds = currentTimeSeconds;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        const bool isReloadPressed = (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS);
        if (isReloadPressed && !m_wasReloadPressed) {
            reloadRequested = true;
        }
        m_wasReloadPressed = isReloadPressed;

        const bool isTogglePressed =
            (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) ||
            (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS);
        if (isTogglePressed && !m_wasCameraTogglePressed) {
            setCameraMode(window, !m_cameraModeActive);
        }
        m_wasCameraTogglePressed = isTogglePressed;

        if (!m_cameraModeActive) {
            return;
        }

        const float speed = m_settings.moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) m_camera.moveForward(deltaSeconds, speed);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) m_camera.moveForward(deltaSeconds, -speed);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) m_camera.moveRight(deltaSeconds, speed);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) m_camera.moveRight(deltaSeconds, -speed);
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) m_camera.moveUp(deltaSeconds, speed);
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) m_camera.moveUp(deltaSeconds, -speed);
    }

    void InputRig::onFramebufferResize(GLFWwindow*, int width, int height) {
        if (width > 0 && height > 0) {
            glViewport(0, 0, width, height);
        }
    }

    void InputRig::onCursorMove(GLFWwindow* window, double xpos, double ypos) {
        auto* rig = static_cast<InputRig*>(glfwGetWindowUserPointer(window));
        if (!rig || !rig->m_cameraModeActive) {
            return;
        }
        rig->handleCursorMove(xpos, ypos);
    }

    void InputRig::handleCursorMove(double xpos, double ypos) {
        if (m_firstMouseSample) {
            m_lastCursorX = xpos;
            m_lastCursorY = ypos;
            m_firstMouseSample = false;
            return;
        }

        const float deltaYawDeg = static_cast<float>(xpos - m_lastCursorX) * m_settings.mouseSensitivity;
        const float deltaPitchDeg = static_cast<float>(m_lastCursorY - ypos) * m_settings.mouseSensitivity;
        m_lastCursorX = xpos;
        m_lastCursorY = ypos;

        m_camera.rotate(deltaYawDeg, deltaPitchDeg);
    }

} // namespace p1
