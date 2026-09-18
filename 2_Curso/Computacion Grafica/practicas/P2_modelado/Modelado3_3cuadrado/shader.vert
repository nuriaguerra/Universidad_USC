#version 330 core

layout (location = 0) in vec3 aPos;   // Posición del vértice
layout (location = 1) in vec3 aColor; // Color del vértice

out vec3 ourColor;                    // Color que se pasa al fragment shader

uniform mat4 model;                   // Matriz de transformación

void main()
{
    gl_Position = model * vec4(aPos, 1.0); // Transformación del cubo
    ourColor = aColor;                     // Pasar color
}