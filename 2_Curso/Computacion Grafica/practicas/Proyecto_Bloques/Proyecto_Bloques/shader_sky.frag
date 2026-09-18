#version 330 core
// =============================================================================
//  shader_sky.frag
//
//  Muestrea la textura panoramica del cielo usando proyeccion esferica.
//  Sin iluminacion: la skysphere se ve siempre a plena luminosidad.
//
//  Proyeccion esferica:
//    u = atan(z, x) / (2*PI) + 0.5
//    v = asin(y)/  PI + 0.5
// =============================================================================

in vec3 vPosLocal;

out vec4 FragColor;

uniform sampler2D texturaCielo; // dia o noche, elegida en CPU segun esDeDia

#define PI 3.14159265358979323846

void main()
{
    vec3  dir = normalize(vPosLocal);
    float u  = atan(dir.z, dir.x) / (2.0 * PI) + 0.5;
    float v = asin(clamp(dir.y, -1.0, 1.0)) / PI + 0.5;
    FragColor = texture(texturaCielo, vec2(u, v));
}
