#version 330 core

// ============================================================
// shader.vert - Vertex Shader del Sistema Solar
// ============================================================
//
// Atributos segun el formato del .h de la esfera (stride 8 floats):
//   layout(location = 0) -> posicion  (offset 5)
//   layout(location = 2) -> textura   (offset 3, no se usa)
//   layout(location = 3) -> normal    (offset 0, no se usa)
//
// Para orbitas, anillos e ISS solo se activa el atributo 0.
// ============================================================

layout(location = 0) in vec3 aPos;      // posicion del vertice
layout(location = 2) in vec2 aTexCoord; // textura (no se usa de momento)
layout(location = 3) in vec3 aNormal;   // normal  (no se usa de momento)

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 color;

out vec3 fragColor;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    fragColor   = color;
}
