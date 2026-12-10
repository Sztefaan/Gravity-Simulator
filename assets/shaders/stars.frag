#version 400 core

in vec2 starCorner;
in float brightness;
out vec4 FragColor;

void main()
{
    float r = length(starCorner);
    float core = 1.0 - smoothstep(0.15, 0.55, r);
    float halo = 1.0 - smoothstep(0.0, 1.0, r);
    FragColor = vec4(vec3(0.8, 0.88, 1.0), brightness * (0.7 * core + 0.3 * halo));
}
