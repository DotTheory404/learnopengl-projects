#version 460 core

in vec2 vTexCoord;
in float vViewDist;

uniform sampler2D uAlbedo;
uniform vec3 uTint;

out vec4 FragColor;

void main() {
    vec3 texColor = texture(uAlbedo, vTexCoord).rgb * uTint;

    float fogFactor = clamp((vViewDist - 8.0) / (28.0 - 8.0), 0.0, 1.0);
    vec3 fogColor = vec3(0.14, 0.18, 0.24);

    FragColor = vec4(mix(texColor, fogColor, fogFactor), 1.0);
}
