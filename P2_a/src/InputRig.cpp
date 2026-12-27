#include "InputRig.h"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <algorithm>

namespace p2a {

    InputRig::InputRig(gl_common::Camera& camera, const InputConfig& config)
        : m_camera(camera)
        , m_config(config) {
    }

    void InputRig::attach(GLFWwindow* window) {
        if (!window) {
            return;
        }
        glfwSetWindowUserPointer(window, this);
        glfwSetCursorPosCallback(window, &InputRig::cursorPosCallback);
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        m_cursorCaptured = true;
        m_firstMouse = true;
    }

    void InputRig::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
        auto* rig = static_cast<InputRig*>(glfwGetWindowUserPointer(window));
        if (rig) {
            rig->onCursorPos(xpos, ypos);
        }
    }

    void InputRig::onCursorPos(double xpos, double ypos) {
        if (!m_cursorCaptured) {
            return;
        }
        if (m_firstMouse) {
            m_lastMouseX = xpos;
            m_lastMouseY = ypos;
            m_firstMouse = false;
            return;
        }

        const double dx = xpos - m_lastMouseX;
        const double dy = m_lastMouseY - ypos; 
        m_lastMouseX = xpos;
        m_lastMouseY = ypos;

        m_camera.rotate(
            static_cast<float>(dx) * m_config.mouseSensitivity,
            static_cast<float>(dy) * m_config.mouseSensitivity
        );
    }

    FrameActions InputRig::update(GLFWwindow* window, double currentTimeSeconds) {
        FrameActions actions{};

        if (!m_hasLastTime) {
            m_lastTime = currentTimeSeconds;
            m_hasLastTime = true;
        }
        const double rawDt = std::max(0.0, currentTimeSeconds - m_lastTime);
        m_lastTime = currentTimeSeconds;
        actions.deltaSeconds = static_cast<float>(std::min(rawDt, static_cast<double>(m_config.maxDeltaSeconds)));

        if (!window) {
            return actions;
        }

        const bool cDown = glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS;
        if (cDown && !m_cWasDown) {
            m_cursorCaptured = !m_cursorCaptured;
            m_firstMouse = true;
            glfwSetInputMode(
                window,
                GLFW_CURSOR,
                m_cursorCaptured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL
            );
        }
        m_cWasDown = cDown;

        const bool fDown = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;
        actions.toggleAutoMove = (fDown && !m_fWasDown);
        m_fWasDown = fDown;

        const bool rDown = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
        actions.reloadShaders = (rDown && !m_rWasDown);
        m_rWasDown = rDown;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        const bool mDown = glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS;
        actions.toggleLightMarkers = (mDown && !m_mWasDown);
        m_mWasDown = mDown;

        // (0 = all, 4 = dir, 5 = points, 6 = spot)
        if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS) m_lightingPreset = 0;
        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) m_lightingPreset = 1;
        if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) m_lightingPreset = 2;
        if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) m_lightingPreset = 3;
        actions.lightingPreset = m_lightingPreset;


        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) m_debugMode = 0;
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) m_debugMode = 1;
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) m_debugMode = 2;
        actions.debugMode = m_debugMode;

        glm::vec3 moveDir{ 0.0f };
        const glm::vec3 forward = glm::normalize(glm::vec3(m_camera.front().x, 0.0f, m_camera.front().z));
        const glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) moveDir += forward;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) moveDir -= forward;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) moveDir += right;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) moveDir -= right;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) moveDir.y += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) moveDir.y -= 1.0f;

        if (glm::length(moveDir) > 1e-5f) {
            moveDir = glm::normalize(moveDir);
            m_camera.setPosition(m_camera.position() + moveDir * m_config.moveSpeed * actions.deltaSeconds);
        }

        return actions;
    }

} // namespace p2a
