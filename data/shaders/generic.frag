#version 330 core

// Inputs
in vec3 oPos;
in vec3 oCol;
in vec2 oTex;
in vec3 oNor;

// Outputs
out vec4 FragColor;

// Uniforms
uniform sampler2D tex0;

// Entry Point
void main() {
    vec3 model_normal = normalize(oNor);

    FragColor = texture(tex0, oTex);
}
