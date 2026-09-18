#version 330 core
// =============================================================
//  shader_luz.vert  -  Vertex shader de iluminacion (Phong)
//
//  Para que el fragment shader pueda calcular la luz correctamente
//  necesita dos datos POR CADA FRAGMENTO:
//    - FragPos : posicion del fragmento en world space
//    - Normal  : normal del fragmento en world space
//
//  IMPORTANTE: la normal se transforma con la "Normal Matrix"
//  (transpuesta de la inversa del modelo) para que siga siendo
//  perpendicular a la superficie aunque el objeto este escalado
//  de forma no uniforme. En este proyecto el escalado es uniforme
//  (sol.tamano, planeta.tamano) por lo que model podria usarse
//  directamente, pero la Normal Matrix es la practica correcta.
// =============================================================

layout(location = 0) in vec3 aPos;       // posicion    (offset 5 en esfera.h)
layout(location = 2) in vec2 aTexCoord;  // textura     (no se usa)
layout(location = 3) in vec3 aNormal;    // normal      (offset 0 en esfera.h)

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Salidas al fragment shader
out vec3 FragPos;   // posicion en world space
out vec3 Normal;    // normal en world space

void main()
{
    // Posicion en world space (para calcular la direccion de la luz)
    vec4 worldPos = model * vec4(aPos, 1.0);
    FragPos = vec3(worldPos);

    // Normal Matrix: transpuesta de la inversa de la submatriz 3x3 del modelo.
    // Se usa mat3(model) porque solo nos importa la rotacion/escala, no la traslacion.
    Normal = mat3(transpose(inverse(model))) * aNormal;

    gl_Position = projection * view * worldPos;
}
