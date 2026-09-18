#version 330 core
// =============================================================================
//  shader_ciudad.vert
//
//  Transforma cada vertice y pasa los datos al fragment shader.
// =============================================================================

layout(location = 0) in vec3  aPos;  // posicion en object space
layout(location = 1) in vec3  aNormal; // normal en object space
layout(location = 2) in vec2  aTexCoord;  // coordenadas de textura
layout(location = 3) in float aAO;  // Ambient Occlusion por vertice [0.7..1.0]

uniform mat4 Mmodel;  // object space - world space
uniform mat4 Mview;   // world space  - view space
uniform mat4 Mproj;   // view space - clip space

out vec3  FragPos; // posicion en world space (para calcular luz en el fragment)
out vec3  Normal;  // normal en world space
out vec2  TexCoord;
out float vAO;  // AO se interpola entre vertices por la GPU

void main()
{
    vec4 worldPos = Mmodel * vec4(aPos, 1.0);
    FragPos = vec3(worldPos);
    Normal = mat3(transpose(inverse(Mmodel))) * aNormal;
    TexCoord = aTexCoord;
    vAO  = aAO;
    gl_Position = Mproj * Mview * worldPos;
}
