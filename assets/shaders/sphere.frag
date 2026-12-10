#version 400 core

uniform vec3 uColor;
uniform sampler2D uTexture;
uniform bool uUseTexture;

in vec2 vUV;
out vec4 FragColor;

void main()
{
    FragColor = uUseTexture ? texture(uTexture, vUV) : vec4(uColor, 1.0);
}
