#pragma once

#include "common/Camera.h"
#include <GLFW/glfw3.h>

namespace p2a {

    struct InputConfig {
        float moveSpeed = 7.0f;
        float mouseSensitivity = 0.12f;
        float maxDeltaSeconds = 0.05f;
    };

    struct FrameActions {
        float deltaSeconds = 0.0f;
        bool toggleAutoMove = false;
        bool toggleLightMarkers = false;
        bool reloadShaders = false;
        int debugMode = 0;      // 0 = lit, 1 = normals, 2 = grayscale
        int lightingPreset = 0; // 0 = combo, 1 = dir, 2 = points, 3 = spot
    };

    class InputRig {
    public:
        InputRig(gl_common::Camera& camera, const InputConfig& config = {});

        void attach(GLFWwindow* window);
        FrameActions update(GLFWwindow* window, double currentTimeSeconds);

    private:
        static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
        void onCursorPos(double xpos, double ypos);

        gl_common::Camera& m_camera;
        InputConfig m_config{};

        bool m_hasLastTime = false;
        double m_lastTime = 0.0;

        bool m_cursorCaptured = true;
        bool m_firstMouse = true;
        double m_lastMouseX = 0.0;
        double m_lastMouseY = 0.0;

        bool m_mWasDown = false;
        int m_lightingPreset = 0;


        bool m_cWasDown = false;
        bool m_fWasDown = false;
        bool m_rWasDown = false;
        int m_debugMode = 0;


    };

} // namespace p2a
