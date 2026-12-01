#version 400 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aCorner;
layout(location = 2) in vec2 aStyle;

uniform mat4 uView;
uniform mat4 uProjection;
uniform vec2 uFramebufferSize;
out vec2 starCorner;
out float brightness;

void main()
{
    gl_Position = uProjection * uView * vec4(aPosition, 1.0);
    gl_Position.xy += aCorner * aStyle.x * gl_Position.w / uFramebufferSize;
    starCorner = aCorner;
    brightness = aStyle.y;
}
