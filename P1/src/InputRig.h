#pragma once

#include "common/Camera.h"
#include <GLFW/glfw3.h>

namespace p1 {

    struct CameraControlSettings {
        float moveSpeed = 6.0f;
        float mouseSensitivity = 0.12f;
        float maxDeltaSeconds = 0.05f;
    };

    class InputRig {
    public:
        explicit InputRig(gl_common::Camera& camera, CameraControlSettings settings = {});

        void attach(GLFWwindow* window);
        void update(GLFWwindow* window, double currentTimeSeconds, bool& reloadRequested);

        [[nodiscard]] bool isCameraModeActive() const noexcept { return m_cameraModeActive; }
        void setCameraMode(GLFWwindow* window, bool active);

    private:
        static void onFramebufferResize(GLFWwindow* window, int width, int height);
        static void onCursorMove(GLFWwindow* window, double xpos, double ypos);

        void handleCursorMove(double xpos, double ypos);

        gl_common::Camera& m_camera;
        CameraControlSettings m_settings{};

        bool m_cameraModeActive = true;
        bool m_firstMouseSample = true;
        double m_lastCursorX = 0.0;
        double m_lastCursorY = 0.0;

        double m_previousTimeSeconds = 0.0;
        bool m_hasPreviousTime = false;

        bool m_wasReloadPressed = false;
        bool m_wasCameraTogglePressed = false;
    };

} // namespace p1
