#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec2 vTexCoord;
out vec3 vWorldPos;
out float vViewDist;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vec4 viewPos  = uView * worldPos;

    vWorldPos   = worldPos.xyz;
    vViewDist   = length(viewPos.xyz);
    vTexCoord   = aTexCoord;
    gl_Position = uProjection * viewPos;
}
