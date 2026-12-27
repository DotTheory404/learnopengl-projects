#version 460 core

in vec2 vTexCoord;
in vec3 vWorldPos;
in float vViewDist;

uniform sampler2D uAlbedo;
uniform vec4 uTint;
uniform vec3 uFogColor;
uniform float uFogDensity;
uniform float uFogStart;

out vec4 FragColor;

void main() {
    vec3 albedo = texture(uAlbedo, vTexCoord).rgb * uTint.rgb;
    float dist = max(vViewDist - uFogStart, 0.0);

    float heightFactor = clamp(1.0 - vWorldPos.y * 0.12, 0.35, 1.35);

    float transmittance = exp(-uFogDensity * heightFactor * dist);

    vec3 finalColor = mix(uFogColor, albedo, transmittance);
    FragColor = vec4(finalColor, uTint.a);
}
