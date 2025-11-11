#version 460

layout(location = 0) in vec2 position; // X and Y position of the shape's points
layout(location = 1) in vec4 color; ///// Color at each of the shape's points
layout(location = 2) in vec2 offset; //// X and Y position of the object (instance)
layout(location = 3) in vec4 rotation; // X and Y position of origin rotation, plus rotation (instance), spare float.

layout(location = 0) out vec4 v_color;

layout(set = 1, binding = 0, std140) uniform camera { // Number of uniforms defined in SDL_CreateGPUShaderInfo
    vec3 viewport;
};

void main() {
    vec2 n_position = ((position / viewport.xy) * 2.);

    gl_Position = vec4(n_position * vec2(viewport.z, -viewport.z), 0.0f, 1.0f);
    v_color = color;
}
