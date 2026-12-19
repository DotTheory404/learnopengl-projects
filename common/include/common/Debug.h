#pragma once

namespace gl_common {

    struct DebugConfig {
        bool synchronous = true;          
        bool breakOnHighSeverity = false; 
        bool logNotifications = false;    
    };

    void initOpenGLDebug(const DebugConfig& config = {});

} // namespace gl_common
