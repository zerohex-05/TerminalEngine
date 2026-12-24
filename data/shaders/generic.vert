#version 330 core

// Layouts
layout (location=0) in vec3 aPos;
layout (location=1) in vec3 aCol;
layout (location=2) in vec2 aTex;
layout (location=3) in vec3 aNor;

// Outputs
out vec3 oPos;
out vec3 oCol;
out vec2 oTex;
out vec3 oNor;

// Uniforms
uniform mat4 cam_matrix;
uniform mat4 cam_model;

// Entry Point
void main() {
    vec4 local = vec4(aPos, 1.0);
    oPos = vec3(cam_model * local);
    gl_Position = cam_matrix * vec4(oPos, 1.0);

    oCol = aCol;
    oTex = aTex;
    oNor = aNor;
}
