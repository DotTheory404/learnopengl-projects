#version 460 core

in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D uAlbedo;

void main() {
    FragColor = texture(uAlbedo, vTexCoord);
}
