#version 330 core
// ================================================================
//  shader_tex.frag  -  Fragment shader: Phong + textura
// Combina la iluminacion con el muestreo de textura.
//
//  Para la Tierra: mezcla dos texturas (superficie + nubes).
//  Para el resto: usa solo texture1.
//
//  El uniform "usarMultitextura" controla si mezclar o no. Evita tener dos shaders distintos para Tierra y el resto.
// ================================================================

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

//Texturas
uniform sampler2D texture1;  // textura principal (superficie)
uniform sampler2D texture2;  // textura secundaria (nubes, solo Tierra)
uniform int usarMultitextura;  // 0 = solo texture1, 1 = mezclar con texture2

// Uniforms de iluminacion
uniform vec3  lightPos;
uniform vec3  lightColor;
uniform vec3  viewPos;
uniform float ambientStrength;
uniform float specularStrength;
uniform float shininess;

void main()
{
    //Color base desde textura
    vec3 colorBase = texture(texture1, TexCoord).rgb;

    //Si es la Tierra, mezclamos la segunda textura (nubes) encima 
    //mix(a, b, t): cuando t=0 sale solo a, cuando t=1 sale solo b

    if (usarMultitextura == 1) {
        vec3 nubes = texture(texture2, TexCoord).rgb;
        colorBase = mix(colorBase, nubes, 0.35); // 35% nubes, 65% superficie
    }

    //Componente ambiental
    //Luz de fondo minima para que la noche no sea negro absoluto
    vec3 ambiental = ambientStrength * lightColor;

    //Componente difusa
    vec3 normal = normalize(Normal);
    vec3 dirLuz = normalize(lightPos - FragPos); //del fragmento al Sol
    float difusa = max(dot(normal, dirLuz), 0.0); //0 en la sombra, 1 de cara al Sol
    vec3 componDifusa = difusa * lightColor;

    //Componente especular (Phong)
    vec3 dirVision = normalize(viewPos - FragPos);
    vec3 dirReflejo = reflect(-dirLuz, normal);
    float espec  = pow(max(dot(dirVision, dirReflejo), 0.0), shininess);
    vec3 componEspec = specularStrength * espec * lightColor;

    // Phong sobre la textura
    vec3 resultado = (ambiental + componDifusa + componEspec) * colorBase;
    FragColor = vec4(resultado, 1.0);
}