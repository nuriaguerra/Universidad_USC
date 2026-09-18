#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

out vec3 vNormal;
out vec3 vFragPos;

uniform mat4 Mmodel;
uniform mat4 Mview;
uniform mat4 Mproj;

void main() {
    vec4 worldPos = Mmodel * vec4(aPos, 1.0);
    vFragPos      = vec3(worldPos);
    vNormal       = mat3(transpose(inverse(Mmodel))) * aNormal;
    gl_Position   = Mproj * Mview * worldPos;
}
