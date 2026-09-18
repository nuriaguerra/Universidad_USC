#version 330 core
// ================================================================
//  shader_tex.vert  -  Vertex shader con iluminacion + textura
//
//  Aadaptado al layout de atributos de esfera.h (stride 8 floats):
//    location 0 -> posicion   (offset 5)
//    location 2 -> texcoord   (offset 3)
//    location 3 -> normal     (offset 0)
// ================================================================

layout(location = 0) in vec3 aPos; //posicion del vertice
layout(location = 2) in vec2 aTexCoord;  //coordenada de textura UV
layout(location = 3) in vec3 aNormal;  //normal del vertice

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Datos que pasamos al fragment shader
out vec3 FragPos; //posicion (para calculo de luz)
out vec3 Normal;  //normal (para calculo de luz)
out vec2 TexCoord;   //coordenada UV (para muestrear la textura)

void main()
{
    //Posicion
    vec4 posicionMundo = model * vec4(aPos, 1.0);
    FragPos = vec3(posicionMundo);

    //corrige la normal si hay escala
    Normal = mat3(transpose(inverse(model))) * aNormal;

    // La UV se pasa sin transformar
    TexCoord = aTexCoord;

    //Posicion final en pantalla
    gl_Position = projection * view * posicionMundo;
}