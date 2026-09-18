#version 330 core
// =============================================================
//  shader_sol.vert  -  Vertex shader del Sol
//
//  El Sol NO recibe iluminacion: es la fuente de luz en si mismo.
//  Solo necesitamos transformar la posicion y pasar el color.
//  Los atributos siguen el mismo layout que el shader original
//  para que el VAO de la esfera funcione sin cambios.
// =============================================================

layout(location = 0) in vec3 aPos;       // posicion del vertice  (offset 5 en esfera.h)
layout(location = 2) in vec2 aTexCoord;  // textura  (no se usa, pero se declara para respetar el stride)
layout(location = 3) in vec3 aNormal;    // normal   (no se usa en el Sol)

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 color;     // color plano del Sol (amarillo/rojo kryptoniano)

out vec3 fragColor;     // color que recibe el fragment shader

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    fragColor   = color;  // solo propagamos el color, sin calculo de luz
}
