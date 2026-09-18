#version 330 core
// =============================================================================
//  shader_sky.vert
//
//  Vertex shader para la skysphere.
//  Solo transforma la posicion; las coordenadas de textura se calculan en el fragment
//  con proyeccion esferica
// =============================================================================

layout(location = 0) in vec3 aPos;

uniform mat4 Mmodel; // traslacion al centro de la camara
uniform mat4 Mview;
uniform mat4 Mproj;

out vec3 vPosLocal;  // posicion en object space para calcular UV en el fragment

void main()
{
    vPosLocal = aPos;
    gl_Position = Mproj * Mview * Mmodel * vec4(aPos, 1.0);
}
