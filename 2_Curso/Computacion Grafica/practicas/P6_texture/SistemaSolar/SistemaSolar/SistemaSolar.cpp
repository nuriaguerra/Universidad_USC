// =============================================================================
//  SistemaSolar.cpp  -  Sistema Solar
// Nuria Guerra Casal
// Iago Leis Fernandez
// =============================================================================

//
// CONTROLES:
//   Flechas          -> rotar camara (modos 0 y 1)
//   Re Pag / Av Pag  -> zoom
//   . / ,            -> acelerar / ralentizar simulacion
//   Espacio          -> velocidad normal (1x)
//   O                -> mostrar/ocultar orbitas
//   0                -> camara perspectiva libre
//   1                -> camara ortografica
//   2                -> telescopio desde la Tierra
//                       Flechas izq/der cambian el planeta objetivo
//   3                -> telescopio Luna -> Tierra
//   4                -> telescopio Tierra -> ISS
//   L                -> Encendder/Apagar luz del sol
//   Esc              -> salir
// ============================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h> 
#include <stdio.h>
#include <iostream>
#include <cmath>    // cosf, sinf, sqrtf
#include <vector>   // std::vector para listas de planetas
#include <BibliotecasCurso/lecturaShader_0_9.h>

//matrices y vectores
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


// Libreria para cargar imagenes (BMP, JPG, PNG) y subirlas como texturas.
// Es necesario para que el stb_image funcione
#define STB_IMAGE_IMPLEMENTATION
#include <./BibliotecasCurso/stb_image.h>

// Array de vertices de la esfera
// Formato de cada vertice (stride = 8 floats):
//   [nx, ny, nz]  normal -> atributo 3 en el shader
//   [u, v]      textura -> atributo 2 en el shader
//   [x, y, z]  posicion -> atributo 0 en el shader
#include "esfera.h"

// Funcion para cargar y compilar shaders desde fichero
extern GLuint setShaders(const char* nVertx, const char* nFrag);

// Identificador del programa de shaders
GLuint shaderProgramSol;   //shader sin iluminacion (para el Sol y geometria auxiliar)
//GLuint shaderProgramLuz;   //shader con iluminacion Phong (para planetas)
GLuint shaderProgramTex;   //shader Phong + textura (para planetas texturizados)

// Ancho y alto de la ventana en pixels
int SCR_WIDTH = 1280;
int SCR_HEIGHT = 720;

//Constantes
#define PI   3.14159265358979323846f
#define GradosToRad (PI / 180.0f) //Para obtener los radianes a partir de los grados
#define NUM_PTS_ORBITA 360 // Puntos que forman la elipse de la orbita
#define DISTANCIA_CAMARA 900.0f // Distancia por defecto de la camara al origen

// Vértices tiene la esfera: cada grupo de 8 floats es un vertice
#define NUM_VTX_ESFERA (int)(sizeof(vertices_esfera) / (8 * sizeof(float)))


//Parametros de luz, modificar kryptoniano para cambiar entre sistema normal y kryptoniano (estrella roja)
static const float luz_color[3] = { 1.0f, 1.0f, 1.0f }; //para kryptoniano { 1.0f, 0.05f, 0.05f }

//Intensidad de la componente ambiental (luz de fondo). Probar con 0.04 noche, 0.10 neutro, 0.25
static const float componente_ambiental = 0.04f;
static const float brillo_especular = 0.5f; //intensidad brillo especular
static const float exponente_expecular = 64.0f;


//Estructura para representar un cuerpo celeste (planeta, satelite, ISS...)
typedef struct {
    const char* nombre; //Nombre del planeta

    float px, py, pz; //Posicion mundial actual (se recalcula cada frame)

    float semieje_a; //Radio medio de la orbita (semieje mayor de la elipse)
    float excentricidad; //Achatamiento de la elipse: 0 = circulo
    float velocidad_trans; //Velocidad orbital en grados por segundo
    float angulo_trans; //Angulo orbital actual

    float velocidad_rot; //Velocidad de rotacion en grados por segundo
    float angulo_rot; //Angulo de rotacion actual

    float inclinacion; //Inclinacion del plano orbital en grados respecto al plano XZ
    float tamano; //Factor de escala del tamaño del cuerpo (radio)

    float color[3]; //Color RGB del planeta (entre 0 y 1)

    unsigned int VAO; //Identificador del VAO de la esfera
    unsigned int VAO_orbita; //Identificador del VAO de la elipse de orbita
    int numVtx; // Numero de vertices para glDrawArrays

    unsigned int textura[2]; //IDs de textura para este cuerpo celeste, valor 0 es sin textura cargada

        //textura[0] = textura principal (la superficie del planeta)
        // textura[1] = segunda textura (solo para la Tierra: capa de nubes)
} objetoCeleste;

//Anillos planetarios (para Saturno, Urano y Neptuno)
unsigned int VAO_anillo_saturno = 0;  //VAO del anillo de Saturno
int vtx_anillo_saturno = 0;  // Numero de vertices del anillo de Saturno
unsigned int VAO_anillo_urano = 0;
int vtx_anillo_urano = 0;
unsigned int VAO_anillo_neptuno = 0;
int vtx_anillo_neptuno = 0;

// IDs de textura de los anillos (no estan en objetoCeleste porque no son esferas)
unsigned int texAnilloSaturno = 0;
unsigned int texAnilloUrano = 0;
unsigned int texAnilloNeptuno = 0;

//ISS, cubo con paneles solares (todos en un mismo VAO)
unsigned int VAO_iss = 0;  // VAO (cubo + paneles)
int vtx_iss = 0;  // Numero de vertices totales de la ISS


//   nombre, px,py,pz, semieje_a, exc, v_trans, a_trans, v_rot, a_rot, incl, tamano, color, VAO, VAO_orbita, numVtx, textura[2]
objetoCeleste sol = { "Sol",    0,0,0,    0, 0.00f,  0,   0,  5,  0,  0.0f,  60, {1.00f,0.90f,0.10f}, 0,0,0, {0,0} };
objetoCeleste mercurio = { "Mercurio", 0,0,0,   90, 0.21f, 47,   0,  3,  0,  0.0f,   5, {0.70f,0.60f,0.50f}, 0,0,0, {0,0} };
objetoCeleste venus = { "Venus",    0,0,0,  140, 0.01f, 35,  45,  2,  0,  0.0f,  13, {0.90f,0.70f,0.40f}, 0,0,0, {0,0} };
objetoCeleste tierra = { "Tierra",   0,0,0,  200, 0.02f, 20,  90, 30,  0,  0.0f,  14, {0.20f,0.40f,0.90f}, 0,0,0, {0,0} };
objetoCeleste luna = { "Luna",     0,0,0,   25, 0.05f, 80,   0, 10,  0,  0.0f,   4, {0.80f,0.80f,0.80f}, 0,0,0, {0,0} };
objetoCeleste iss = { "ISS",      0,0,0,   18, 0.00f,200, 180,  0,  0, 0.0f, 0.4,{0.00f,1.00f,0.90f}, 0,0,0, {0,0} };
objetoCeleste marte = { "Marte",    0,0,0,  280, 0.09f, 15, 150, 29,  0,  0.0f,   8, {0.80f,0.30f,0.10f}, 0,0,0, {0,0} };
objetoCeleste jupiter = { "Jupiter",  0,0,0,  420, 0.05f,  8, 200, 70,  0,  0.0f,  32, {0.80f,0.60f,0.40f}, 0,0,0, {0,0} };
objetoCeleste saturno = { "Saturno",  0,0,0,  580, 0.06f,  6, 270, 65,  0,  0.0f,  28, {0.90f,0.85f,0.55f}, 0,0,0, {0,0} };
objetoCeleste urano = { "Urano",    0,0,0,  730, 0.05f,  4, 310, 40,  0, 0.0f,  18, {0.50f,0.85f,0.90f}, 0,0,0, {0,0} };
objetoCeleste neptuno = { "Neptuno",  0,0,0,  870, 0.01f,  3, 340, 38,  0, 0.0f,  17, {0.20f,0.30f,0.90f}, 0,0,0, {0,0} };
objetoCeleste pluton = { "Pluton",   0,0,0, 1020, 0.25f,  2,  60, 15,  0, 7.0f,   3, {0.85f,0.75f,0.70f}, 0,0,0, {0,0} };


//Listas de punteros a los planetas: para bucles de dibujo y seleccion de telescopio.

// Lista de todos los cuerpos (para asignarles el VAO de la esfera)
objetoCeleste* todos[] = { &sol, &mercurio, &venus, &tierra, &luna, &iss, &marte, &jupiter, &saturno, &urano, &neptuno, &pluton };
int numTodos = 12;  // Numero de elementos en la lista todos[]

// Lista de planetas que orbitan el Sol (para dibujar sus orbitas y usarlos en el telescopio)
objetoCeleste* planetas[] = { &mercurio, &venus, &tierra, &marte, &jupiter, &saturno, &urano, &neptuno, &pluton };
int numPlanetas = 9;  // Numero de elementos en la lista planetas[]

//Variables de tiempo
double currentTime = 0.0; //Tiempo actual desde que arranco GLFW
double lastTime = 0.0; //Tiempo del frame anterior
double lapsoTime = 0.0; //diferencia entre frames (segundos)
int nbFrames = 0; //Contador de frames para calcular FPS
float velocidadSimulacion = 1.0f;  // Multiplicador de velocidad: 1=normal, 2=doble, etc.

//Variables de cámara
int   modoCamara = 0; // 0=perspectiva libre, 1=ortografica, 2=telescopio planetas, 3=luna->tierra, 4=tierra->iss

// Camara perspectiva libre (modo 0)
float camYaw = 0.0f;   //Rotacion horizontal de la camara en grados
float camPitch = 30.0f;  //Rotacion vertical de la camara en grados
float camDistancia = 900.0f; //Distancia de la camara al centro de la escena

// Camara ortografica (modo 1)
float alpha = 0.0f;  //Angulo horizontal de la camara ortografica
float beta = 30.0f * GradosToRad; //Angulo vertical de la camara ortografica

// Telescopio (modo 2): indice del planeta que se esta observando desde la Tierra
int planetaSeleccionado = 2;  // Por defecto apunta a Marte (indice 2 en planetas[])

// Mostrar u ocultar las lineas de orbita (se alterna con tecla O)
bool mostrarOrbitas = true;

// Controla si el Sol emite luz. Con luz apagada solo queda la componente ambiental minima
// Se activa/desactiva con la tecla L.
bool luzSolEncendida = true;

//viewPos global: es la posición actual de la cámara, es necesario para el cálculo del shader de luz
glm::vec3 viewPos = glm::vec3(0.0f, DISTANCIA_CAMARA, 0.0f);

//El stride (distancia entre vertices) es 8 floats porque cada vertice tiene: normal(3) + textura(2) + posicion(3) = 8
int crearEsfera(unsigned int& vao) {

    unsigned int vbo;  //Buffer Object: almacena los datos en la GPU
    glGenVertexArrays(1, &vao);  //Crea el VAO (guarda como leer el VBO)
    glGenBuffers(1, &vbo);  //Crea el VBO (almacena los vertices)

    glBindVertexArray(vao);  //Activa el VAO para configurarlo
    glBindBuffer(GL_ARRAY_BUFFER, vbo); //Activa el VBO

    //Sube todos los vertices al VBO en la memoria de la GPU
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

    // Atributo 0 = posicion: 3 floats, stride=8, empieza en el offset 5
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(0);

    // Atributo 2 = textura: 2 floats, stride=8, empieza en el offset 3
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Atributo 3 = normal: 3 floats, stride=8, empieza en el offset 0
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0); //Desvincula el VBO
    glBindVertexArray(0);  //Desvincula el VAO

    return NUM_VTX_ESFERA; //Devuelve cuantos vertices tiene la esfera
}

//Formula parametrica de la elipse: 
//x = a * cos(t)
//z = b * sin(t)    donde b = a * sqrt(1 - e^2)

void crearElipse(unsigned int& vao, float a, float e) {
    float b = a * sqrtf(1.0f - e * e);  //Calculo del semieje menor de la elipse

    //Array estatico para los puntos de la elipse: cada punto tiene 3 floats (x, y, z), y hay NUM_PTS_ORBITA puntos
    float puntos[(NUM_PTS_ORBITA + 1) * 3];

    //Generamos los puntos distribuidos uniformemente
    for (int i = 0; i <= NUM_PTS_ORBITA; i++) {
        float t = 2.0f * PI * i / NUM_PTS_ORBITA;  //Angulo de 0 a 2*PI

        puntos[i * 3 + 0] = a * cosf(t);  // Coordenada X del punto
        puntos[i * 3 + 1] = 0.0f;  // Coordenada Y = 0 (plano horizontal)
        puntos[i * 3 + 2] = b * sinf(t);  // Coordenada Z del punto
    }

    unsigned int vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(puntos), puntos, GL_STATIC_DRAW);

    //Solo atributo 0 (posicion), stride = 3 floats
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

//Genera un disco con agujero para los anillos, se usan dos vertices (radio exterior e interior)
//Cada vertice tiene: posicion(3) + normal(3) + texcoord(2) = 8 floats
//La normal apunta hacia +Y (arriba) porque el anillo es un disco horizontal.
int crearAnillo(unsigned int& vao, float radioInt, float radioExt, int seg) {
    // 2 vertices por segmento (exterior + interior), 8 floats cada uno
    int numVertices = (seg + 1) * 2;

     //Array dinámico para los vértices del anillo, no se puede hacer sin new porque no se conoce el tamaño en tiempo de compilación
    float* vertices = new float[numVertices * 8];

    int idx = 0; //Generamos los vértices del anillo

    for (int i = 0; i <= seg; i++) {

        float t = 2.0f * PI * (float)i / seg; //Angulo actual en radianes
        float c = cosf(t); //Componente coseno
        float s = sinf(t); //Componente seno
        float v_coord = (float)i / seg; // coordenada V: 0 al inicio, 1 al final del giro

        //Vertice exterior del anillo
        vertices[idx++] = radioExt * c;// X exterior (se multiplica por el coseno para obtener la coordenada X)
        vertices[idx++] = 0.0f;// Y = 0 (plano horizontal)
        vertices[idx++] = radioExt * s;// Z exterior (se multiplica por el seno para obtener la coordenada Z)
        vertices[idx++] = 0.0f; // normal X
        vertices[idx++] = 1.0f;   // normal Y = 1 (apunta hacia arriba)
        vertices[idx++] = 0.0f;  // normal Z
        vertices[idx++] = 1.0f; // U = exterior
        vertices[idx++] = v_coord; // V = posicion angular

        // Vertice interior del anillo (crea el agujero): U=0.0 (borde interior, el agujero)
        vertices[idx++] = radioInt * c; // X interior
        vertices[idx++] = 0.0f; // Y = 0
        vertices[idx++] = radioInt * s;// Z interior
        vertices[idx++] = 0.0f; // normal X
        vertices[idx++] = 1.0f;   // normal Y = 1 (apunta hacia arriba)
        vertices[idx++] = 0.0f;  // normal Z
        vertices[idx++] = 0.0f; // U = interior
        vertices[idx++] = v_coord;  // V = posicion angular
    }

    unsigned int vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(GL_ARRAY_BUFFER, numVertices * 8 * sizeof(float), vertices, GL_STATIC_DRAW);

    // Atributo 0 = posicion: 3 floats, stride=8, offset=0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo 2 = texcoord: 2 floats, stride=8, offset=6
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Atributo 3 = normal: 3 floats, stride=8, offset=3
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return numVertices;// Numero de vertices, ya dividido entre 8

    //Liberamos la memoria del array dinámico
    delete[] vertices;
}

// Genera la geometria de la ISS: cubo central + dos paneles solares.
// Formato de cada vertice: posicion(3) + normal(3) + texcoord(2) = 8 floats
// Mismo stride que la esfera para poder usar el mismo shader con iluminacion Phong.
// Las normales apuntan hacia fuera de cada cara del cubo.
int crearISS(unsigned int& vao) {

    //Formato: x, y, z,  nx, ny, nz,  u, v  (8 floats por vertice)
    float v[] = {
        //Cara trasera (normal apunta hacia -Z)
        -0.5f,-0.5f,-0.5f,  0, 0,-1,  0.0f,0.0f,
         0.5f,-0.5f,-0.5f,  0, 0,-1,  1.0f,0.0f,
         0.5f, 0.5f,-0.5f,  0, 0,-1,  1.0f,1.0f,
         0.5f, 0.5f,-0.5f,  0, 0,-1,  1.0f,1.0f,
        -0.5f, 0.5f,-0.5f,  0, 0,-1,  0.0f,1.0f,
        -0.5f,-0.5f,-0.5f,  0, 0,-1,  0.0f,0.0f,

        //Cara delantera (normal apunta hacia +Z)
        -0.5f,-0.5f, 0.5f,  0, 0, 1,  0.0f,0.0f,
         0.5f,-0.5f, 0.5f,  0, 0, 1,  1.0f,0.0f,
         0.5f, 0.5f, 0.5f,  0, 0, 1,  1.0f,1.0f,
         0.5f, 0.5f, 0.5f,  0, 0, 1,  1.0f,1.0f,
        -0.5f, 0.5f, 0.5f,  0, 0, 1,  0.0f,1.0f,
        -0.5f,-0.5f, 0.5f,  0, 0, 1,  0.0f,0.0f,

        //Cara izquierda (normal apunta hacia -X)
        -0.5f,-0.5f,-0.5f, -1, 0, 0,  0.0f,0.0f,
        -0.5f,-0.5f, 0.5f, -1, 0, 0,  1.0f,0.0f,
        -0.5f, 0.5f, 0.5f, -1, 0, 0,  1.0f,1.0f,
        -0.5f, 0.5f, 0.5f, -1, 0, 0,  1.0f,1.0f,
        -0.5f, 0.5f,-0.5f, -1, 0, 0,  0.0f,1.0f,
        -0.5f,-0.5f,-0.5f, -1, 0, 0,  0.0f,0.0f,

        //Cara derecha (normal apunta hacia +X)
         0.5f,-0.5f,-0.5f,  1, 0, 0,  0.0f,0.0f,
         0.5f,-0.5f, 0.5f,  1, 0, 0,  1.0f,0.0f,
         0.5f, 0.5f, 0.5f,  1, 0, 0,  1.0f,1.0f,
         0.5f, 0.5f, 0.5f,  1, 0, 0,  1.0f,1.0f,
         0.5f, 0.5f,-0.5f,  1, 0, 0,  0.0f,1.0f,
         0.5f,-0.5f,-0.5f,  1, 0, 0,  0.0f,0.0f,

         //Cara superior (normal apunta hacia +Y)
         -0.5f, 0.5f,-0.5f,  0, 1, 0,  0.0f,0.0f,
          0.5f, 0.5f,-0.5f,  0, 1, 0,  1.0f,0.0f,
          0.5f, 0.5f, 0.5f,  0, 1, 0,  1.0f,1.0f,
          0.5f, 0.5f, 0.5f,  0, 1, 0,  1.0f,1.0f,
         -0.5f, 0.5f, 0.5f,  0, 1, 0,  0.0f,1.0f,
         -0.5f, 0.5f,-0.5f,  0, 1, 0,  0.0f,0.0f,

         //Cara inferior (normal apunta hacia -Y)
         -0.5f,-0.5f,-0.5f,  0,-1, 0,  0.0f,0.0f,
          0.5f,-0.5f,-0.5f,  0,-1, 0,  1.0f,0.0f,
          0.5f,-0.5f, 0.5f,  0,-1, 0,  1.0f,1.0f,
          0.5f,-0.5f, 0.5f,  0,-1, 0,  1.0f,1.0f,
         -0.5f,-0.5f, 0.5f,  0,-1, 0,  0.0f,1.0f,
         -0.5f,-0.5f,-0.5f,  0,-1, 0,  0.0f,0.0f,

         //===== PANEL SOLAR IZQUIERDO =====
         //Normal calculada como perpendicular al plano del panel.
         // El panel va de (-3,-0.5,-1.2) a (-1,0.2,1.2). Usamos (0, 0.9, -0.4) normalizada aproximadamente.
         -3.0f,-0.5f,-1.2f,  0.0f, 0.894f,-0.447f,  0.0f,0.0f,
         -1.0f,-0.2f,-1.2f,  0.0f, 0.894f,-0.447f,  1.0f,0.0f,
         -1.0f, 0.2f, 1.2f,  0.0f, 0.894f,-0.447f,  1.0f,1.0f,
         -1.0f, 0.2f, 1.2f,  0.0f, 0.894f,-0.447f,  1.0f,1.0f,
         -3.0f, 0.5f, 1.2f,  0.0f, 0.894f,-0.447f,  0.0f,1.0f,
         -3.0f,-0.5f,-1.2f,  0.0f, 0.894f,-0.447f,  0.0f,0.0f,

         // ===== PANEL SOLAR DERECHO =====
         // Misma normal que el izquierdo (paneles paralelos)
          3.0f,-0.5f,-1.2f,  0.0f, 0.894f,-0.447f,  0.0f,0.0f,
          1.0f,-0.2f,-1.2f,  0.0f, 0.894f,-0.447f,  1.0f,0.0f,
          1.0f, 0.2f, 1.2f,  0.0f, 0.894f,-0.447f,  1.0f,1.0f,
          1.0f, 0.2f, 1.2f,  0.0f, 0.894f,-0.447f,  1.0f,1.0f,
          3.0f, 0.5f, 1.2f,  0.0f, 0.894f,-0.447f,  0.0f,1.0f,
          3.0f,-0.5f,-1.2f,  0.0f, 0.894f,-0.447f,  0.0f,0.0f,
    };


    unsigned int vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    //Atributo 0 = posicion: 3 floats, stride=8, offset=0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //Atributo 2 = texcoord: 2 floats, stride=8, offset=6
    //offset 6 porque despues de xyz(3) y normal(3) estan las UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Atributo 3 = normal: 3 floats, stride=8, offset=3
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Numero de vertices: floats totales / 8 (porque stride = 8 floats por vertice)
    return (int)(sizeof(v) / (8 * sizeof(float)));
}

//Configura el estado inicial de OpenGL.
void openGlInit() {
    glClearDepth(1.0f); // Valor inicial del depth buffer
    glClearColor(0.01f, 0.01f, 0.05f, 1.0f);// Color de fondo: negro azulado
    glEnable(GL_DEPTH_TEST); // Activa el z-buffer: los objetos cercanos tapan a los lejanos
    glEnable(GL_CULL_FACE); // Activa el culling: no dibuja caras traseras
    glCullFace(GL_BACK); // Elimina la cara trasera de cada triangulo
    glFrontFace(GL_CCW);  // Los triangulos con vertices en sentido antihorario son la cara frontal
}


// Carga un fichero de imagen del disco y lo sube a la GPU.
// Devuelve el ID de la textura OpenGL. Si falla, devuelve 0.

unsigned int cargarTextura(const char* ruta) {
    unsigned int idTextura;

    //Generamos un ID de textura en la GPU (igual que glGenVertexArrays para VAOs)
    glGenTextures(1, &idTextura);
    glBindTexture(GL_TEXTURE_2D, idTextura); //Activamos esta textura para configurarla

    //si las coordenadas UV salen de [0,1] la imagen se repite
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    //Filtrado bilineal: suaviza la textura al ampliar o reducir
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //Cargamos la imagen del disco con stb_image
    int ancho, alto, canales;

    //flip vertical: OpenGL tiene el origen de textura abajo-izquierda,
    //las imagenes lo tienen arriba-izquierda.
    stbi_set_flip_vertically_on_load(1);
    unsigned char* datos = stbi_load(ruta, &ancho, &alto, &canales, 0);

    if (datos) {
        //Subimos la imagen a la GPU. GL_RGB para BMP/JPG (3 canales)
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, datos);
        printf("Textura cargada: %s (%dx%d)\n", ruta, ancho, alto);
    }
    else {
        printf("ERROR: no se pudo cargar la textura: %s\n", ruta);
        glDeleteTextures(1, &idTextura);
        idTextura = 0; //devolvemos 0 para indicar fallo
    }

    //Liberamos la imagen de la RAM (ya esta en la GPU)
    stbi_image_free(datos);
    glBindTexture(GL_TEXTURE_2D, 0); //Desvinculamos la textura activa

    return idTextura;
}


// Asigna una textura a cada cuerpo celeste llamando a cargarTextura().
// Los ficheros de imagen deben estar en la misma carpeta que el ejecutable

void cargarTodasLasTexturas() {

    sol.textura[0] = cargarTextura("sol.jpg"); //sol, amarillo-anaranjada
    mercurio.textura[0] = cargarTextura("mercurio.jpg"); //mercurio, gris + crateres
    venus.textura[0] = cargarTextura("venus.jpg"); // Venus, naranja
    tierra.textura[0] = cargarTextura("tierra.jpg"); //Tierra, oceanos + continentes
    tierra.textura[1] = cargarTextura("tierra_nubes.jpg"); //Tierra, segunda textura de nubes para multitextura
    luna.textura[0] = cargarTextura("luna.jpg"); //Luna, gris + crateres
    iss.textura[0] = cargarTextura("iss.jpg");
    marte.textura[0] = cargarTextura("marte.jpg");
    jupiter.textura[0] = cargarTextura("jupiter.jpg");
    saturno.textura[0] = cargarTextura("saturno.jpg");
    urano.textura[0] = cargarTextura("urano.jpg");
    neptuno.textura[0] = cargarTextura("neptuno.jpg");
    pluton.textura[0] = cargarTextura("pluton.jpg");

    // Anillos planetarios: texturas semitransparentes con patron radial
    texAnilloSaturno = cargarTextura("saturno_anillo.png");
    texAnilloUrano = cargarTextura("urano_anillo.png");
    texAnilloNeptuno = cargarTextura("neptuno_anillo.png");
}



// Crea todos los VAOs necesarios y los asigna a cada objeto.
//Todos los planetas comparten el mismo VAO de esfera, la diferencia visual viene de la matriz model (translate+rotate+scale).

void crearGeometria() {

    //Crear la esfera y compartirla con todos los planetas
    unsigned int vaoEsfera; // VAO de la esfera compartida
    int numVtx = crearEsfera(vaoEsfera); // Sube la esfera a la GPU

    //Asignamos el mismo VAO a todos los cuerpos celestes
    for (int i = 0; i < numTodos; i++) {
        if (todos[i] != &iss) {   //No asignar esfera a la ISS, queremos que sea un cuadrado
            todos[i]->VAO = vaoEsfera; //El resto usan la misma esfera
            todos[i]->numVtx = numVtx; //Todos tienen el mismo numero de vertices
        }
    }

    //Crear la geometria de la ISS
    vtx_iss = crearISS(VAO_iss);    // Cubo + 2 paneles solares

    //Crear las orbitas de los planetas (elipses centradas en el Sol)
    crearElipse(mercurio.VAO_orbita, mercurio.semieje_a, mercurio.excentricidad);
    crearElipse(venus.VAO_orbita, venus.semieje_a, venus.excentricidad);
    crearElipse(tierra.VAO_orbita, tierra.semieje_a, tierra.excentricidad);
    crearElipse(marte.VAO_orbita, marte.semieje_a, marte.excentricidad);
    crearElipse(jupiter.VAO_orbita, jupiter.semieje_a, jupiter.excentricidad);
    crearElipse(saturno.VAO_orbita, saturno.semieje_a, saturno.excentricidad);
    crearElipse(urano.VAO_orbita, urano.semieje_a, urano.excentricidad);
    crearElipse(neptuno.VAO_orbita, neptuno.semieje_a, neptuno.excentricidad);
    crearElipse(pluton.VAO_orbita, pluton.semieje_a, pluton.excentricidad);

    //Crear las orbitas de la Luna e ISS (elipses centradas en la Tierra)
    //El VAO de la orbita se crea centrado en el origen y al dibujarlo se translada a donde este la Tierra.
    crearElipse(luna.VAO_orbita, luna.semieje_a, luna.excentricidad);
    crearElipse(iss.VAO_orbita, iss.semieje_a, iss.excentricidad);

    // Crear los anillos planetarios
    // radioInterior = 1.4 * tamano del planeta
    // radioExterior = 2.4 * tamano del planeta

    vtx_anillo_saturno = crearAnillo(VAO_anillo_saturno, saturno.tamano * 1.4f, saturno.tamano * 2.4f, 128);
    vtx_anillo_urano = crearAnillo(VAO_anillo_urano, urano.tamano * 1.5f, urano.tamano * 2.0f, 128);
    vtx_anillo_neptuno = crearAnillo(VAO_anillo_neptuno, neptuno.tamano * 1.4f, neptuno.tamano * 1.8f, 128);
}


void tiempo() {
    static double unSegundo = 0.0; // Acumula tiempo para mostrar FPS cada segundo

    currentTime = glfwGetTime(); // Tiempo actual en segundos desde el inicio
    nbFrames++;  // Contamos un frame mas
    lapsoTime = currentTime - lastTime; // Tiempo del ultimo frame (delta time)
    unSegundo += lapsoTime; // Acumulamos para el contador de FPS

    // Si ha pasado 1 segundo, mostramos los FPS y reiniciamos el contador
    if (unSegundo >= 1.0) {
        printf("%d FPS  |  Velocidad: %.1fx  |  Camara: %d\n", nbFrames, velocidadSimulacion, modoCamara);
        nbFrames = 0; // Reiniciamos el contador de frames
        unSegundo = 0.0; // Reiniciamos el acumulador de tiempo
    }

    lastTime = currentTime; // Guardamos el tiempo actual para el siguiente frame
}

// Actualiza la posicion de un planeta en su orbita eliptica.

void moverPlaneta(objetoCeleste& obj, float dt, float centroX, float centroY, float centroZ) {
    // Actualizar el angulo de traslacion (movimiento orbital) 
    obj.angulo_trans += obj.velocidad_trans * dt; // Avanza el angulo segun la velocidad orbital
    if (obj.angulo_trans > 360.0f) {  // Si supera una vuelta completa
        obj.angulo_trans -= 360.0f;  // Lo reiniciamos para evitar valores enormes
    }

    // Actualizar el angulo de rotacion
    obj.angulo_rot += obj.velocidad_rot * dt;  // Avanza la rotacion propia
    if (obj.angulo_rot > 360.0f) {  // Si supera una vuelta
        obj.angulo_rot -= 360.0f;
    }

    // Calcular la nueva posicion en la elipse
    float a = obj.semieje_a; // Semieje mayor de la elipse
    float b = a * sqrtf(1.0f - obj.excentricidad * obj.excentricidad); // Semieje menor
    float ang = obj.angulo_trans * GradosToRad; // Angulo en radianes
    float lx = a * cosf(ang);  // Desplazamiento horizontal
    float lz = b * sinf(ang);  // Desplazamiento en la elipse
    float incl = obj.inclinacion * GradosToRad;  // Inclinacion orbital en radianes

    //Misma formula de la elipse que antes, pero ahora con el centro de orbita (centroX, centroY, centroZ) y la inclinacion del plano orbital

    //Posicion final: centro de la orbita + desplazamiento de la elipse inclinada
    obj.px = centroX + lx; // X: traslacion del centro + desplazamiento orbital
    obj.py = centroY + (-lz * sinf(incl)); // Y: sale de la inclinacion del plano orbital
    obj.pz = centroZ + (lz * cosf(incl)); // Z: desplazamiento en el plano orbital inclinado
}

void movimiento() {

    // dt = tiempo del frame * multiplicador de velocidad
    // Si velocidadSimulacion = 2, todo va el doble de rapido
    float dt = (float)lapsoTime * velocidadSimulacion;

    // SOL: solo rota sobre si mismo, no se traslada
    sol.angulo_rot += sol.velocidad_rot * dt; // Incrementa el angulo de rotacion del Sol
    if (sol.angulo_rot > 360.0f) {// Control de desbordamiento, si supera una vuelta completa, lo reiniciamos
        sol.angulo_rot -= 360.0f;
    }
    sol.px = 0.0f;  // El Sol esta fijo en el origen de la escena
    sol.py = 0.0f;
    sol.pz = 0.0f;

    // PLANETAS ORBITANDO EL SOL
    // Centro de orbita = (0,0,0) para todos ellos
    moverPlaneta(mercurio, dt, 0.0f, 0.0f, 0.0f); // Mercurio orbita el Sol
    moverPlaneta(venus, dt, 0.0f, 0.0f, 0.0f); // Venus orbita el Sol
    moverPlaneta(tierra, dt, 0.0f, 0.0f, 0.0f); // Tierra orbita el Sol
    moverPlaneta(marte, dt, 0.0f, 0.0f, 0.0f); // Marte orbita el Sol
    moverPlaneta(jupiter, dt, 0.0f, 0.0f, 0.0f); // Jupiter orbita el Sol
    moverPlaneta(saturno, dt, 0.0f, 0.0f, 0.0f); // Saturno orbita el Sol
    moverPlaneta(urano, dt, 0.0f, 0.0f, 0.0f); // Urano orbita el Sol
    moverPlaneta(neptuno, dt, 0.0f, 0.0f, 0.0f); // Neptuno orbita el Sol
    moverPlaneta(pluton, dt, 0.0f, 0.0f, 0.0f); // Pluton orbita el Sol

    // SATELITES ORBITANDO LA TIERRA
    moverPlaneta(luna, dt, tierra.px, tierra.py, tierra.pz); // Luna orbita la Tierra
    moverPlaneta(iss, dt, tierra.px, tierra.py, tierra.pz); // ISS orbita la Tierra
}

//Cada función de cámar actualiza la variable global viewPos para que el shader de luz calcule el reflejo correcto

// La posicion de la camara se calcula con coordenadas esfericas:
//   x = distancia * cos(pitch) * sin(yaw)
//   y = distancia * sin(pitch)
//   z = distancia * cos(pitch) * cos(yaw)

void setupCamaraPerspectiva(unsigned int viewLoc, unsigned int projLoc) {
    float yr = camYaw * GradosToRad; // Yaw en radianes
    float pr = camPitch * GradosToRad; // Pitch en radianes

    //Calculamos la posición y la guardamos en viewPos
    viewPos = glm::vec3(
        camDistancia * cosf(pr) * sinf(yr), // X (horizontal)
        camDistancia * sinf(pr), // Y (altura)
        camDistancia * cosf(pr) * cosf(yr)  // Z (profundidad)
    );

    // Matriz de proyeccion perspectiva: objetos lejanos se ven mas pequenos
    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f), // Campo de vision, en grados convertido a radianes
        (float)SCR_WIDTH / (float)SCR_HEIGHT, // Aspect ratio de la ventana
        1.0f,  // Plano cercano (near): no se ven objetos mas cercanos que 1 unidad
        12000.0f // Plano lejano (far): se ven objetos hasta 12000 unidades de distancia
    );

    // Matriz de vista: define posicion y orientacion de la camara
    // Miramos siempre al origen (0,0,0), con Y hacia arriba
    glm::mat4 view = glm::lookAt(viewPos, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

    // Enviamos las matrices al shader
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

//Proyeccion ortografica: no hay perspectiva (los objetos lejanos tienen el mismo tamano que los cercanos)

void setupCamaraOrtografica(unsigned int viewLoc, unsigned int projLoc) {
    // Escalamos el volumen visible con el aspect ratio para que la imagen no se deforme al redimensionar la ventana
    float aspect = (float)SCR_WIDTH / (float)SCR_HEIGHT;

    glm::mat4 projection = glm::ortho(
        -700.0f * aspect,  //izquierda (se multiplica por aspect para mantener la proporcion al redimensionar)
        700.0f * aspect,  //derecha
        -700.0f, //abajo
        700.0f,  //arriba
        1.0f, //near (plano cercano)
        5000.0f  //far  (plano lejano)
    );

    // Posicion de la camara en coordenadas esfericas con los angulos alpha y beta
    viewPos = glm::vec3(
        DISTANCIA_CAMARA * sinf(alpha) * cosf(beta), // X
        DISTANCIA_CAMARA * sinf(beta),               // Y
        DISTANCIA_CAMARA * cosf(alpha) * cosf(beta)  // Z
    );

    glm::mat4 view = glm::lookAt(viewPos, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}



void setupTelescope(unsigned int viewLoc, unsigned int projLoc, objetoCeleste& origen, objetoCeleste& destino) {
    // Proyeccion perspectiva para el telescopio
    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),  // Campo de vision
        (float)SCR_WIDTH / SCR_HEIGHT, // Aspect ratio
        0.1f,   // Near: muy cerca para ver la ISS
        5000.0f  // Far: suficiente para ver planetas lejanos
    );

    viewPos = glm::vec3(origen.px, origen.py, origen.pz);  // Posicion del observador
    glm::vec3 pDe = glm::vec3(destino.px, destino.py, destino.pz); // Posicion del objetivo

    // Camara mirando de pOr(observador) hacia pDe (objetivo), con Y hacia arriba
    glm::mat4 view = glm::lookAt(viewPos, pDe, glm::vec3(0, 1, 0));

    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

//Selecciona y aplica la camara activa segun modoCamara, se llama dos veces por frame

void aplicarCamara(unsigned int viewLoc, unsigned int projLoc) {
    if (modoCamara == 0)
        setupCamaraPerspectiva(viewLoc, projLoc);   // Vista libre perspectiva

    else if (modoCamara == 1)
        setupCamaraOrtografica(viewLoc, projLoc);  // Vista libre ortografica

    else if (modoCamara == 2)
        setupTelescope(viewLoc, projLoc, tierra, *planetas[planetaSeleccionado]); // Tierra -> planeta

    else if (modoCamara == 3)
        setupTelescope(viewLoc, projLoc, luna, tierra);   // Luna -> Tierra

    else if (modoCamara == 4)
        setupTelescope(viewLoc, projLoc, tierra, iss);   // Tierra -> ISS
}


//Se llama automaticamente cuando el usuario redimensiona la ventana
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    SCR_WIDTH = width; // Actualizamos el ancho guardado
    SCR_HEIGHT = height; // Actualizamos el alto guardado
    glViewport(0, 0, width, height); // Ajustamos el viewport de OpenGL
}

void framebuffer_tam_callback(GLFWwindow* window, int width, int height) {
    SCR_WIDTH = width;
    SCR_HEIGHT = height;
    glViewport(0, 0, width, height);
}


// Teclas que se consultan cada frame (mientras estan pulsadas).

void processInput(GLFWwindow* window) {
    // Cerrar la ventana con Escape
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    //Camara perspectiva libre (modo 0): orbita con flechas, zoom con RePag/AvPag
    if (modoCamara == 0) {
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) camYaw -= 0.5f;  // Girar camara a la izquierda
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) camYaw += 0.5f;  //Girar camara a la derecha
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) camPitch = fminf(camPitch + 0.5f, 89.0f); // Subir camara
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) camPitch = fmaxf(camPitch - 0.5f, 1.0f); // Bajar camara
        if (glfwGetKey(window, GLFW_KEY_PAGE_UP) == GLFW_PRESS) camDistancia = fmaxf(camDistancia - 5.0f, 80.0f); // Acercar zoom
        if (glfwGetKey(window, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS) camDistancia += 5.0f;  // Alejar zoom
    }

    // Camara ortografica (modo 1): rotar el punto de vista con las flechas
    if (modoCamara == 1) {
        float v = 0.5f * GradosToRad; // Velocidad de giro en radianes
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) alpha -= v;   // Girar horizontalmente
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) alpha += v;   // Girar horizontalmente
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) beta = fminf(beta + v, PI * 0.49f); // Subir angulo
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) beta = fmaxf(beta - v, 0.01f); // Bajar angulo
    }

    // Velocidad de simulacion
    if (glfwGetKey(window, GLFW_KEY_PERIOD) == GLFW_PRESS) velocidadSimulacion *= 1.01f;  // Acelerar
    if (glfwGetKey(window, GLFW_KEY_COMMA) == GLFW_PRESS) velocidadSimulacion = fmaxf(velocidadSimulacion * 0.99f, 0.05f); // Ralentizar (minimo 0.05x)
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) velocidadSimulacion = 1.0f;  // Velocidad normal
}

// Teclas de disparo unico (solo se procesan una vez al pulsar).

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action != GLFW_PRESS) return; // Solo procesamos cuando se pulsa, no cuando se suelta

    // mostrar u ocultar las elipses de trayectoria
    if (key == GLFW_KEY_O) mostrarOrbitas = !mostrarOrbitas;

    // Cambiar modo de camara
    if (key == GLFW_KEY_0) modoCamara = 0; // Perspectiva libre
    if (key == GLFW_KEY_1) modoCamara = 1; // Ortografica libre
    if (key == GLFW_KEY_2) modoCamara = 2; // Telescopio Tierra -> planeta
    if (key == GLFW_KEY_3) modoCamara = 3; // Telescopio Luna -> Tierra
    if (key == GLFW_KEY_4) modoCamara = 4; // Telescopio Tierra -> ISS

    // Encender/apagar la luz del Sol
    if (key == GLFW_KEY_L) {
        luzSolEncendida = !luzSolEncendida;
        printf("Luz del Sol: %s\n", luzSolEncendida ? "ENCENDIDA" : "APAGADA");
    }

    // Control de seleccion del telescopio (modo 2)
    // Flecha derecha: pasar al siguiente planeta
    // Flecha izquierda: volver al planeta anterior
    if (modoCamara == 2) {
        if (key == GLFW_KEY_RIGHT) {
            // Avanzar al siguiente planeta en la lista (circular)
            planetaSeleccionado = (planetaSeleccionado + 1) % numPlanetas;

            // Saltamos la Tierra porque no tiene sentido mirar a donde estamos (sale negro en el telescopio)
            if (planetas[planetaSeleccionado] == &tierra)
                planetaSeleccionado = (planetaSeleccionado + 1) % numPlanetas;

            printf("Telescopio -> %s\n", planetas[planetaSeleccionado]->nombre); //Información en consola
        }

        if (key == GLFW_KEY_LEFT) {
            // Retroceder al planeta anterior (circular)
            planetaSeleccionado = (planetaSeleccionado - 1 + numPlanetas) % numPlanetas;

            // Saltamos la Tierra
            if (planetas[planetaSeleccionado] == &tierra)
                planetaSeleccionado = (planetaSeleccionado - 1 + numPlanetas) % numPlanetas;

            printf("Telescopio -> %s\n", planetas[planetaSeleccionado]->nombre);
        }
    }
}

//Ahora envia "objectColor" en lugar de solo "color" porque el shader de luz usa ese nombre de uniform para el color base del planeta

void dibujarPlaneta(objetoCeleste& obj, unsigned int modelLoc, unsigned int objectColorLoc) {
    glm::mat4 M = glm::mat4(1.0f); // Empezamos con la matriz identidad

    // 1. Traslacion: mueve el planeta a su posicion en el sistema solar
    M = glm::translate(M, glm::vec3(obj.px, obj.py, obj.pz));

    // 2. Rotacion: gira el planeta sobre su eje Y (rotacion propia)
    M = glm::rotate(M, obj.angulo_rot * GradosToRad, glm::vec3(0, 1, 0));

    // 3. Escalado uniforme: ajusta el tamano del planeta
    M = glm::scale(M, glm::vec3(obj.tamano, obj.tamano, obj.tamano));

    // Enviamos la matriz al shader (uniform "model")
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(M));

    // Enviamos el color al shader (uniform "color")
    glUniform3fv(objectColorLoc, 1, obj.color);

    // Dibujamos usando el VAO del planeta
    glBindVertexArray(obj.VAO);
    glDrawArrays(GL_TRIANGLES, 0, obj.numVtx);
}


// activa la textura del cuerpo celeste antes de dibujar.

void dibujarPlanetaTextura(objetoCeleste& obj, //el cuerpo celeste a dibujar
    unsigned int modelLoc,
    unsigned int tex1Loc,
    unsigned int tex2Loc,
    unsigned int multiTexLoc)
{
    // Matriz de modelo: traslacion + rotacion + escala (igual que dibujarPlaneta)
    glm::mat4 M = glm::mat4(1.0f);
    M = glm::translate(M, glm::vec3(obj.px, obj.py, obj.pz));
    M = glm::rotate(M, obj.angulo_rot * GradosToRad, glm::vec3(0, 1, 0));
    M = glm::scale(M, glm::vec3(obj.tamano, obj.tamano, obj.tamano));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(M));

    // Activar textura principal en la unidad 0
    glActiveTexture(GL_TEXTURE0);               // seleccionamos la unidad 0
    glBindTexture(GL_TEXTURE_2D, obj.textura[0]); // vinculamos la textura del planeta
    glUniform1i(tex1Loc, 0);                    // le decimos al shader: "texture1" = unidad 0

    // Multitextura: si el planeta tiene segunda textura (solo la Tierra)
    if (obj.textura[1] != 0) {
        glActiveTexture(GL_TEXTURE1);   //seleccionamos la unidad 1
        glBindTexture(GL_TEXTURE_2D, obj.textura[1]); //vinculamos las nubes
        glUniform1i(tex2Loc, 1);  // "texture2" = unidad 1
        glUniform1i(multiTexLoc, 1); //activamos la mezcla en el fragment shader
    }
    else {
        glUniform1i(multiTexLoc, 0);//Sin segunda textura: le decimos al shader que no mezcle
    }

    // Dibujamos
    glBindVertexArray(obj.VAO);
    glDrawArrays(GL_TRIANGLES, 0, obj.numVtx);
}


//Contiene todo el codigo de dibujo de un frame.
// Se llama desde el while del main para mantenerlo ordenado.

void dibujo(
    //Uniforms del shader plano (Sol, orbitas, anillos, ISS)
    unsigned int modelLoc_sol, unsigned int viewLoc_sol,
    unsigned int projLoc_sol, unsigned int colorLoc_sol,

    //Uniforms del shader de textura + Phong (planetas)
    unsigned int modelLoc_tex, unsigned int viewLoc_tex,
    unsigned int projLoc_tex,
    unsigned int lightPosLoc, unsigned int lightColorLoc,
    unsigned int viewPosLoc, unsigned int ambientStrengthLoc,
    unsigned int specularStrengthLoc, unsigned int shininessLoc,
    unsigned int tex1Loc, unsigned int tex2Loc,
    unsigned int multiTexLoc)
{
    //Limpiamos el buffer de color y el de profundidad al inicio de cada frame
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 M; // Matriz de transformacion reutilizada para cada objeto

    //orbitas, anillos e ISS no necesitan iluminacion ni textura
    glUseProgram(shaderProgramSol);
    aplicarCamara(viewLoc_sol, projLoc_sol);


    // Solo se dibujan si mostrarOrbitas == true (toggle con tecla O)
    if (mostrarOrbitas) {
        float gris[3] = { 0.35f, 0.35f, 0.35f }; // Color gris para las orbitas

        // Orbitas de los planetas (centradas en el Sol = origen)
        for (int i = 0; i < numPlanetas; i++) {
            M = glm::mat4(1.0f); // Identidad
            M = glm::rotate(M, planetas[i]->inclinacion * GradosToRad, glm::vec3(1, 0, 0)); // Inclinar el plano orbital
            glUniformMatrix4fv(modelLoc_sol, 1, GL_FALSE, glm::value_ptr(M));                // Enviar matriz
            glUniform3fv(colorLoc_sol, 1, gris);  // Color gris
            glBindVertexArray(planetas[i]->VAO_orbita);  // Seleccionar el VAO de la orbita
            glDrawArrays(GL_LINE_LOOP, 0, NUM_PTS_ORBITA + 1); // Dibujar la elipse como lineas
        }

        // Orbita de la Luna (centrada en la posicion actual de la Tierra)
        M = glm::mat4(1.0f);
        M = glm::translate(M, glm::vec3(tierra.px, tierra.py, tierra.pz)); // Trasladar al centro = Tierra
        M = glm::rotate(M, luna.inclinacion * GradosToRad, glm::vec3(1, 0, 0)); // Inclinar el plano
        glUniformMatrix4fv(modelLoc_sol, 1, GL_FALSE, glm::value_ptr(M));
        glUniform3fv(colorLoc_sol, 1, gris);
        glBindVertexArray(luna.VAO_orbita);
        glDrawArrays(GL_LINE_LOOP, 0, NUM_PTS_ORBITA + 1);

        // Orbita de la ISS (centrada en la posicion actual de la Tierra)
        M = glm::mat4(1.0f);
        M = glm::translate(M, glm::vec3(tierra.px, tierra.py, tierra.pz)); // Centro = Tierra
        M = glm::rotate(M, iss.inclinacion * GradosToRad, glm::vec3(1, 0, 0)); // ISS tiene inclinacion 51.6 grados
        glUniformMatrix4fv(modelLoc_sol, 1, GL_FALSE, glm::value_ptr(M));
        glUniform3fv(colorLoc_sol, 1, gris);
        glBindVertexArray(iss.VAO_orbita);
        glDrawArrays(GL_LINE_LOOP, 0, NUM_PTS_ORBITA + 1);
    }


    // La ISS recibira solo luz ambiental (sin normales en su VBO).
    // Los anillos son discos planos: culling desactivado.
    // Se usa el mismo shaderProgramTex que los planetas.

    //Todos los cuerpos celestes con esfera reciben aqui iluminacion y se dibujan con su textura. La Tierra usa dos texturas.
    glUseProgram(shaderProgramTex);

    //La camara ya actualizo viewPos en el bloque anterior, pero necesitamos enviar view y projection a este shader tambien.
    aplicarCamara(viewLoc_tex, projLoc_tex);

    // Uniforms de iluminacion (se envian una vez por frame)
    // Posicion del Sol: siempre en el origen de world space
    glUniform3f(lightPosLoc, 0.0f, 0.0f, 0.0f);

    //Si el Sol esta apagado, la luz difusa y especular se anulan (color negro).
    //Solo queda la componente ambiental minima (componente_ambiental), que permite ver las orbitas y los planetas tenuemente sin luz directa.
    
    float colorLuzActual[3];
    if (luzSolEncendida) { //Con la luz encendida se usa el color definido en luz_color[].
        colorLuzActual[0] = luz_color[0];
        colorLuzActual[1] = luz_color[1];
        colorLuzActual[2] = luz_color[2];
    }
    else {
        // Luz apagada: color negro -> difusa=0, especular=0
        colorLuzActual[0] = 0.0f;
        colorLuzActual[1] = 0.0f;
        colorLuzActual[2] = 0.0f;
    }
    glUniform3fv(lightColorLoc, 1, colorLuzActual);

    // Posicion de la camara (actualizada por aplicarCamara)
    glUniform3fv(viewPosLoc, 1, glm::value_ptr(viewPos));

    // Parametros del material
    glUniform1f(ambientStrengthLoc, componente_ambiental);
    glUniform1f(specularStrengthLoc, brillo_especular);
    glUniform1f(shininessLoc, exponente_expecular);

    // El Sol no recibe luz de fuera, es el que emite. Para simularlo
    // ponemos ambientStrength=1 (maxima luz ambiental) y sin difusa/especular.

    glUniform1f(ambientStrengthLoc, 1.0f);
    glUniform1f(specularStrengthLoc, 0.0f);
    glUniform1f(shininessLoc, 1.0f);
    dibujarPlanetaTextura(sol, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);

    // Restauramos los parametros normales para el resto de planetas
    glUniform1f(ambientStrengthLoc, componente_ambiental);
    glUniform1f(specularStrengthLoc, brillo_especular);
    glUniform1f(shininessLoc, exponente_expecular);

    //La Tierra (tierra.textura[1] != 0) activara automaticamente la multitextura.
    dibujarPlanetaTextura(mercurio, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(venus, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(tierra, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc); // multitextura
    dibujarPlanetaTextura(luna, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(marte, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(jupiter, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(saturno, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(urano, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(neptuno, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);
    dibujarPlanetaTextura(pluton, modelLoc_tex, tex1Loc, tex2Loc, multiTexLoc);

    // ISS: la ISS orbita la Tierra y recibe iluminacion Phong del Sol.
    // Los paneles solares son planos (sin grosor), desactivamos culling para verlos por ambas caras.

    glDisable(GL_CULL_FACE);
    {
        glm::mat4 M = glm::mat4(1.0f);
        M = glm::translate(M, glm::vec3(iss.px, iss.py, iss.pz));
        M = glm::scale(M, glm::vec3(iss.tamano));
        glUniformMatrix4fv(modelLoc_tex, 1, GL_FALSE, glm::value_ptr(M));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, iss.textura[0]); // textura metalica
        glUniform1i(tex1Loc, 0);
        glUniform1i(multiTexLoc, 0); // una sola textura

        glBindVertexArray(VAO_iss);
        glDrawArrays(GL_TRIANGLES, 0, vtx_iss);
    }

    glEnable(GL_CULL_FACE);

    // Anillos: discos planos con textura
    // Se ven por arriba y por abajo (culling desactivado).
    glDisable(GL_CULL_FACE);
    glUniform1i(multiTexLoc, 0); //todos los anillos usan una sola textura
    {
        // Anillo de Saturno (inclinacion 27 grados)
        glm::mat4 M = glm::mat4(1.0f);
        M = glm::translate(M, glm::vec3(saturno.px, saturno.py, saturno.pz));
        M = glm::rotate(M, 27.0f * GradosToRad, glm::vec3(1, 0, 0));
        glUniformMatrix4fv(modelLoc_tex, 1, GL_FALSE, glm::value_ptr(M));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texAnilloSaturno);
        glUniform1i(tex1Loc, 0);
        glBindVertexArray(VAO_anillo_saturno);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, vtx_anillo_saturno);
    }
    {
        // Anillo de Urano (inclinacion 98 grados, casi tumbado)
        glm::mat4 M = glm::mat4(1.0f);
        M = glm::translate(M, glm::vec3(urano.px, urano.py, urano.pz));
        M = glm::rotate(M, 98.0f * GradosToRad, glm::vec3(1, 0, 0));
        glUniformMatrix4fv(modelLoc_tex, 1, GL_FALSE, glm::value_ptr(M));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texAnilloUrano);
        glUniform1i(tex1Loc, 0);
        glBindVertexArray(VAO_anillo_urano);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, vtx_anillo_urano);
    }
    {
        // Anillo de Neptuno (inclinacion 29 grados)
        glm::mat4 M = glm::mat4(1.0f);
        M = glm::translate(M, glm::vec3(neptuno.px, neptuno.py, neptuno.pz));
        M = glm::rotate(M, 29.0f * GradosToRad, glm::vec3(1, 0, 0));
        glUniformMatrix4fv(modelLoc_tex, 1, GL_FALSE, glm::value_ptr(M));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texAnilloNeptuno);
        glUniform1i(tex1Loc, 0);
        glBindVertexArray(VAO_anillo_neptuno);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, vtx_anillo_neptuno);
    }
    glEnable(GL_CULL_FACE);

    glBindVertexArray(0); // Desvinculamos el ultimo VAO
}

int main()
{
    // Inicializar GLFW
    glfwInit(); // Arranca la libreria de ventanas
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // OpenGL 3.x
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); // OpenGL x.3
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // Perfil moderno

    // Crear la ventana
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Sistema Solar Iluminado", NULL, NULL);
    if (!window) {
        std::cout << "Error creando ventana GLFW\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window); // Vincula el contexto OpenGL a la ventana
    glfwSetKeyCallback(window, keyCallback); // Registra el callback de teclado
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); // Registra el callback de redimension

    // Cargar las funciones de OpenGL con GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Error cargando GLAD\n";
        return -1;
    }

    openGlInit(); // Configuracion inicial de OpenGL
    glEnable(GL_TEXTURE_2D); // habilitamos texturas 2D
    crearGeometria();  // Crea todos los VAOs y los sube a la GPU
    cargarTodasLasTexturas(); //carga todas las imagenes y las sube a la GPU

    //Compilación de los shaders 
    // shaderProgramSol: shader plano(color sin lighting).
    // shaderProgramLuz: shader luz completo.
    shaderProgramSol = setShaders("shader_sol.vert", "shader_sol.frag");
    //shaderProgramLuz = setShaders("shader_luz.vert", "shader_luz.frag");
    shaderProgramTex = setShaders("shader_tex.vert", "shader_tex.frag"); // Phong + textura


    // Obtenemos las "direcciones" de los uniforms en el shader
    unsigned int modelLoc_sol = glGetUniformLocation(shaderProgramSol, "model");       // Uniform de la matriz model
    unsigned int viewLoc_sol = glGetUniformLocation(shaderProgramSol, "view");        // Uniform de la matriz view
    unsigned int projLoc_sol = glGetUniformLocation(shaderProgramSol, "projection");  // Uniform de la matriz projection
    unsigned int colorLoc_sol = glGetUniformLocation(shaderProgramSol, "color");       // Uniform del color


    //cambiamos shaderProgramLuz por shaderProgramTex
    unsigned int modelLoc_tex = glGetUniformLocation(shaderProgramTex, "model");
    unsigned int viewLoc_tex = glGetUniformLocation(shaderProgramTex, "view");
    unsigned int projLoc_tex = glGetUniformLocation(shaderProgramTex, "projection");
    unsigned int lightPosLoc = glGetUniformLocation(shaderProgramTex, "lightPos");
    unsigned int lightColorLoc = glGetUniformLocation(shaderProgramTex, "lightColor");
    unsigned int viewPosLoc = glGetUniformLocation(shaderProgramTex, "viewPos");
    unsigned int ambientStrengthLoc = glGetUniformLocation(shaderProgramTex, "ambientStrength");
    unsigned int specularStrengthLoc = glGetUniformLocation(shaderProgramTex, "specularStrength");
    unsigned int shininessLoc = glGetUniformLocation(shaderProgramTex, "shininess");
    unsigned int tex1Loc = glGetUniformLocation(shaderProgramTex, "texture1");
    unsigned int tex2Loc = glGetUniformLocation(shaderProgramTex, "texture2");
    unsigned int multiTexLoc = glGetUniformLocation(shaderProgramTex, "usarMultitextura");


    lastTime = glfwGetTime(); // Inicializamos el tiempo para el primer frame

    // Instrucciones en consola
    printf("=== SISTEMA SOLAR ILUMINADO ===\n");
    printf("Flechas         : rotar camara\n");
    printf("Re Pag / Av Pag : zoom (modo 0)\n");
    printf(". / ,           : acelerar / ralentizar\n");
    printf("Espacio         : velocidad normal (1x)\n");
    printf("O               : mostrar/ocultar orbitas\n");
    printf("0               : camara perspectiva libre\n");
    printf("1               : camara ortografica\n");
    printf("2               : telescopio Tierra->planeta (flechas para cambiar)\n");
    printf("3               : telescopio Luna->Tierra\n");
    printf("4               : telescopio Tierra->ISS\n\n");
    printf("L               : encender/apagar luz del Sol\n");

    while (!glfwWindowShouldClose(window)) {
        processInput(window); // Leer teclas continuas (mientras estan pulsadas)
        tiempo(); // Calcular delta time y mostrar FPS
        movimiento();  // Actualizar posiciones de todos los planetas

       // Todo el render esta en renderizar(), el main queda limpio
        dibujo(
            modelLoc_sol, viewLoc_sol, projLoc_sol, colorLoc_sol,
            modelLoc_tex, viewLoc_tex, projLoc_tex,
            lightPosLoc, lightColorLoc, viewPosLoc,
            ambientStrengthLoc, specularStrengthLoc, shininessLoc,
            tex1Loc, tex2Loc, multiTexLoc
        );

        glfwSwapBuffers(window);  // Intercambia el buffer trasero con el delantero (muestra el frame)
        glfwPollEvents(); // Procesa eventos de teclado, raton, redimension, etc.
    }

    // Es obligatorio liberar los recursos de la GPU al cerrar.
    glDeleteVertexArrays(1, &sol.VAO);           // VAO de la esfera compartida
    glDeleteVertexArrays(1, &VAO_iss);           // VAO del cubo + paneles de la ISS
    glDeleteVertexArrays(1, &mercurio.VAO_orbita);
    glDeleteVertexArrays(1, &venus.VAO_orbita);
    glDeleteVertexArrays(1, &tierra.VAO_orbita);
    glDeleteVertexArrays(1, &luna.VAO_orbita);
    glDeleteVertexArrays(1, &iss.VAO_orbita);
    glDeleteVertexArrays(1, &marte.VAO_orbita);
    glDeleteVertexArrays(1, &jupiter.VAO_orbita);
    glDeleteVertexArrays(1, &saturno.VAO_orbita);
    glDeleteVertexArrays(1, &urano.VAO_orbita);
    glDeleteVertexArrays(1, &neptuno.VAO_orbita);
    glDeleteVertexArrays(1, &pluton.VAO_orbita);
    glDeleteVertexArrays(1, &VAO_anillo_saturno);
    glDeleteVertexArrays(1, &VAO_anillo_urano);
    glDeleteVertexArrays(1, &VAO_anillo_neptuno);

    // Liberar texturas de la GPU
    for (int i = 0; i < numTodos; i++) {
        if (todos[i]->textura[0] != 0) {
            glDeleteTextures(1, &todos[i]->textura[0]);
        }
        if (todos[i]->textura[1] != 0) {
            glDeleteTextures(1, &todos[i]->textura[1]);
        }
    }
    // Liberamos las texturas de los anillos (no estan en la estructura objetoCeleste)
    if (texAnilloSaturno != 0) glDeleteTextures(1, &texAnilloSaturno);
    if (texAnilloUrano != 0) glDeleteTextures(1, &texAnilloUrano);
    if (texAnilloNeptuno != 0) glDeleteTextures(1, &texAnilloNeptuno);

    glDeleteProgram(shaderProgramSol); // Libera el programa de shaders de la GPU
    glDeleteProgram(shaderProgramTex);
    glfwTerminate();                // Cierra GLFW y libera sus recursos
    return 0;
}