#version 460 core

in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D uAlbedo;
uniform vec3 uTint;

void main() {
    //FragColor = texture(uAlbedo, vTexCoord);

    vec4 texColor = texture(uAlbedo, vTexCoord);
    FragColor = vec4(texColor.rgb * uTint, texColor.a);
}
