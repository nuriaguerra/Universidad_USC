#version 330 core

// =============================================================
//  shader_luz.frag  -  Fragment shader de iluminacion (Phong)
//
//  Implementa el modelo de iluminacion de Phong con tres componentes:
//
//  1. AMBIENTE (ambient):
//     Luz indirecta que llega desde todas direcciones. Simula la luz
//     rebotada del entorno. Sin esta componente el lado oscuro del
//     planeta seria negro absoluto (que en espacio puede ser correcto,
//     pero queda mejor con un minimo de luz ambiental muy baja).
//
//  2. DIFUSA (diffuse):
//     La componente principal. Depende del angulo entre la normal del
//     fragmento y la direccion hacia la luz (ley de Lambert).
//     dot(normal, lightDir) = cos(angulo).
//     Si el fragmento apunta al Sol -> bien iluminado (dia).
//     Si apunta al lado contrario -> diff = 0 -> noche.
//     Esto crea la separacion dia/noche que pide el enunciado.
//
//  3. ESPECULAR (specular):
//     Reflejo brillante del Sol en el planeta. Depende del angulo
//     entre el rayo reflejado y la direccion hacia la camara.
//     El exponente (shininess) controla que tan "metalico" es el brillo.
//     Un shininess alto = brillo muy concentrado (tipo metal pulido).
//     Un shininess bajo = brillo difuso (tipo plastico mate).
//
//  La formula final de Phong:
//    resultado = (ambient + diffuse + specular) * objectColor
// =============================================================

in vec3 FragPos;   // posicion del fragmento en world space (del vertex shader)
in vec3 Normal;    // normal del fragmento en world space

out vec4 FragColor;

// Uniforms enviados desde el C++
uniform vec3 lightPos;         // posicion del Sol en world space (0,0,0)
uniform vec3 lightColor;       // color de la luz del Sol (blanco normal o rojo kryptoniano)
uniform vec3 viewPos;          // posicion de la camara (para el calculo especular)
uniform vec3 objectColor;      // color base del planeta
uniform float ambientStrength; // intensidad de la luz ambiental (0.0 - 1.0)
uniform float specularStrength;// intensidad del brillo especular (0.0 - 1.0)
uniform float shininess;       // exponente especular (mayor = brillo mas concentrado)

void main()
{
    // ---- 1. COMPONENTE AMBIENTAL ----
    // Luz de fondo que simula luz rebotada. Muy baja en el espacio.
    vec3 ambient = ambientStrength * lightColor;

    // ---- 2. COMPONENTE DIFUSA (Lambert) ----
    vec3 norm     = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos); // direccion del fragmento al Sol

    // max(0) evita valores negativos: si el fragmento apunta al lado contrario del Sol
    // la contribucion difusa es 0 (noche), nunca negativa.
    float diff    = max(dot(norm, lightDir), 0.0);
    vec3 diffuse  = diff * lightColor;

    // ---- 3. COMPONENTE ESPECULAR (Phong) ----
    vec3 viewDir    = normalize(viewPos - FragPos);     // direccion al observador
    vec3 reflectDir = reflect(-lightDir, norm);         // rayo reflejado

    // El exponente (shininess) eleva la cosena: cuanto mayor, mas estrecho el brillo
    float spec      = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular   = specularStrength * spec * lightColor;

    // ---- COLOR FINAL ----
    // Suma de las tres componentes modulada por el color base del objeto
    vec3 result = (ambient + diffuse + specular) * objectColor;
    FragColor   = vec4(result, 1.0);
}
