#version 330 core
// =============================================================================
//  shader_ciudad.frag
// =============================================================================

in vec3  FragPos;
in vec3  Normal;
in vec2  TexCoord;
in float vAO;

out vec4 FragColor;

// Uniforms de iluminacion
uniform vec3  colorObj;
uniform vec3  luzDir;
uniform float ambiente;
uniform vec3  viewPos;

// Textura base
uniform sampler2D textura;
uniform int  usarTextura;

// Bloques emisivos
uniform int  esEmisivo;
uniform vec3 colorEmisivo;

// Luces puntuales
#define MAX_LUCES 36
struct LuzPuntual {
    vec3  posicion;
    vec3  color;
    float radio;
    int   activa;
};
uniform LuzPuntual lucesPuntuales[MAX_LUCES];

// calcularLuzPuntual()
vec3 calcularLuzPuntual(LuzPuntual luz, vec3 N, vec3 fragPos, vec3 V, vec3 colorBase)
{
    if (luz.activa == 0) return vec3(0.0);
    vec3  dirL  = normalize(luz.posicion - fragPos);
    float dist  = length(luz.posicion - fragPos);
    if (dist > luz.radio) return vec3(0.0);
    float att  = 1.0 - clamp(dist / luz.radio, 0.0, 1.0);
    float diff = max(dot(N, dirL), 0.0);
    vec3  H    = normalize(dirL + V);
    float spec = pow(max(dot(N, H), 0.0), 16.0);
    return (diff * luz.color * colorBase * 1.8 + spec * luz.color * 0.3) * att;
}

void main()
{
    // Bloques emisivos: sin calculo de luz
    if (esEmisivo == 1) {
        FragColor = vec4(colorEmisivo, 1.0);
        return;
    }

    // Color base: textura o color plano
    vec3  colorBase;
    float alphaBase = 1.0; // alpha de la textura (1.0 para opacos, <1 para cristal)
    if (usarTextura == 1) {
        vec4 s = texture(textura, TexCoord);

        // Para el cristal no descartamos con alpha < 0.05: dejamos pasar todo y usamos el alpha en FragColor para el blending.
        // Para opacos el alpha de la textura sera siempre >= 0.99.
        colorBase = s.rgb;
        alphaBase = s.a;
    } else {
        colorBase = colorObj;
    }

    vec3 N = normalize(Normal);
    vec3 V = normalize(viewPos - FragPos);

    // 1. Ambiente
    vec3 Camb = colorBase * ambiente;

    // 2. Difusa Lambert
    vec3  dirSol = normalize(-luzDir);
    float difusa = max(dot(N, dirSol), 0.0);
    vec3  Cdif   = colorBase * difusa * (1.0 - ambiente) * min(ambiente / 0.40, 1.0);

    // 3. Especular Blinn-Phong
    vec3  H = normalize(dirSol + V);
    float eSol = pow(max(dot(N, H), 0.0), 16.0);
    vec3  Cesp = vec3(eSol * 0.08 * max(N.y, 0.0) * min(ambiente / 0.30, 1.0));

    // 4. AO
    vec3 colorSolar = (Camb + Cdif + Cesp) * vAO;

    // 5. Luces puntuales
    vec3 totalPunt = vec3(0.0);
    for (int i = 0; i < MAX_LUCES; i++)
        totalPunt += calcularLuzPuntual(lucesPuntuales[i], N, FragPos, V, colorBase);

    // Para opacos: alphaBase = 1.0 (sin cambio visible).
    // Para cristal: alphaBase = alpha de tex_cristal.png (transparente).
    FragColor = vec4(colorSolar + totalPunt, alphaBase);
}
