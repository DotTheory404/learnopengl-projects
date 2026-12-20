#version 460 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 vTexCoord;

uniform vec2 uOffset;
uniform float uScale;
uniform float uDepth;
uniform vec2 uAspectScale; 

void main() {
    vTexCoord = aTexCoord;
    vec2 pos = (aPos * uScale + uOffset) * uAspectScale;
    gl_Position = vec4(pos, uDepth, 1.0);
}
