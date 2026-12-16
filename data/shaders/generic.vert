#version 330 core

// Layouts
layout (location=0) in vec3 aPos;
layout (location=1) in vec3 aCol;
layout (location=2) in vec2 aTex;
layout (location=3) in vec3 aNor;
layout (location=4) in vec4 aJnt;
layout (location=5) in vec4 aWgt;

// Outputs
out vec3 oPos;
out vec3 oCol;
out vec2 oTex;
out vec3 oNor;

// Uniforms
uniform mat4 cam_matrix;
uniform mat4 cam_model;
uniform int u_skinned;
uniform mat4 bones[64];

// Entry Point
void main() {
    vec4 local = vec4(aPos, 1.0);

    if (u_skinned == 1) {
        vec4 acc = vec4(0.0);
        for (int i = 0; i < 4; ++i) {
            int j = int(aJnt[i]);
            acc += (bones[j] * vec4(aPos, 1.0)) * aWgt[i];
        }
        local = acc;
    }
    
    oPos = vec3(cam_model * local);
    gl_Position = cam_matrix * vec4(oPos, 1.0);

    oCol = aCol;
    oTex = aTex;
    oNor = aNor;
}
