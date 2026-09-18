// =============================================================================
//  Ciudad.cpp  -  Ciudad de cubos/voxels
//  Nuria Guerra Casal  y  Iago Leis Fernandez
// =============================================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <BibliotecasCurso/lecturaShader_0_9.h>

#define STB_IMAGE_IMPLEMENTATION
#include <BibliotecasCurso/stb_image.h>  //carga imagenes JPG/PNG del disco a memoria

#include <iostream>
#include <vector>  // vector: lista dinamica, como un array que crece solo
#include <unordered_map> // mapa hash: busqueda de elementos en O(1) por clave
#include <cmath> // funciones matematicas: cosf, sinf...
#include <string>

// =============================================================================
//  CONSTANTES GLOBALES
// =============================================================================

static const int ANCHO_VENTANA = 1280; // resolucion horizontal en pixels
static const int ALTO_VENTANA = 720;    // resolucion vertical en pixels
static const float PI = 3.14159265358979f;
static const int VERTS_CUBO = 36;  // un cubo tiene 6 caras * 2 triangulos * 3 vertices
static const int MAX_LUCES = 36;  // maximo de luces puntuales que puede manejar el shader

// =============================================================================
//  TIPOS DE BLOQUE
//  Cada bloque del mundo tiene un tipo que determina su textura y comportamiento.
// =============================================================================

static const int TIPO_ASFALTO = 0;
static const int TIPO_FACHADA = 1;
static const int TIPO_ACERA = 2;
static const int TIPO_LUZ_BASE = 3;
static const int TIPO_LUZ_BLANCA = 3;
static const int TIPO_LUZ_NAR = 4;   // luz naranja (neon)
static const int TIPO_PIEDRA = 5;
static const int TIPO_METAL = 6;
static const int TIPO_CRISTAL = 7;   // semitransparente, se dibuja aparte
static const int NUM_TIPOS = 8;   // total de tipos distintos

// Nombres que aparecen en la consola al seleccionar cada tipo
static const char* NOMBRES_TIPO[NUM_TIPOS] = {
    "Asfalto", "Fachada", "Acera",
    "Luz Blanca", "Luz Naranja", "Piedra", "Metal", "Cristal"
};

// Color RGB que emiten los bloques de luz (blanca y naranja)
static const glm::vec3 COLOR_LUZ[2] = {
    {1.0f, 1.0f, 0.95f}, // blanca
    {1.0f, 0.55f, 0.1f}, // naranja tipo neon
};

// Hasta que distancia ilumina cada tipo de luz
static const float RADIO_LUZ[2] = { 15.0f, 5.0f };

// =============================================================================
//  objetoEscena
//  Solo la usamos para la skysphere (la esfera del cielo).
// =============================================================================

typedef struct {
    float px, py, pz; // posicion en el mundo)
    float sx, sy, sz; // escala en cada eje
    unsigned int VAO;       // identificador del VAO en la GPU
    int   num_vert;         // numero de vertices para dibujar
} objetoEscena;

// La skysphere es una esfera gigante (radio 300) centrada en la camara que hace de cielo
objetoEscena skySphere = { 0,0,0, 300,300,300, 0, 0 };

// =============================================================================
//  MUNDO
//
//  El mundo es un conjunto de bloques en posiciones enteras (x,y,z).
//  Guardamos cada bloque en dos estructuras a la vez:
//    - mundoMap:   permite saber si hay bloque en (x,y,z) en O(1) (busqueda rapida)
//    - mundoArray: permite recorrer todos los bloques rapidamente al dibujar
//
//  Ambas siempre tienen exactamente los mismos bloques (invariante).
// =============================================================================

// Funcion hash personalizada para usar glm::ivec3 como clave del mapa (por defecto C++ no sabe hashear vectores de 3 enteros)
struct IVec3Hash {
    size_t operator()(const glm::ivec3& v) const {
        size_t h = std::hash<int>()(v.x);
        h ^= std::hash<int>()(v.y) + 0x9e3779b9 + (h << 6) + (h >> 2);  // mezcla Y en el hash
        h ^= std::hash<int>()(v.z) + 0x9e3779b9 + (h << 6) + (h >> 2);  // mezcla Z en el hash
        return h;
    }
};

// Un elemento del mundo: posicion entera y tipo de bloque
struct EntradaMundo {
    glm::ivec3 pos;
    int tipo;
};

std::unordered_map<glm::ivec3, int, IVec3Hash> mundoMap;   // mapa hash para busqueda O(1)
std::vector<EntradaMundo> mundoArray; // lista para iterar al dibujar

bool mundoCambiadoAO = true; // indica si hay que recalcular el AO (sombras de contacto)
int tipoSeleccionado = TIPO_FACHADA;  // tipo de bloque activo para colocar con Z

// =============================================================================
//  FISICA: BLOQUES EN CAIDA LIBRE
//
//  Cuando se quita un bloque que sostenia a otros, los bloques que quedan flotando caen con gravedad real (cinematica: v=v0+g*dt, y=y0+v*dt).
//  Al llegar al suelo desaparecen.
// =============================================================================

// Representa un bloque que esta cayendo en este momento
struct BloqueCayendo {
    glm::ivec3 posOriginal;  // celda de donde salio (ya no existe en mundoMap)
    int tipo; // para saber con que textura dibujarlo mientras cae
    float posY; // posicion Y continua (decimal, cambia cada frame)
    float velocidadY;   // velocidad vertical actual (empieza en 0, se hace negativa)
};

std::vector<BloqueCayendo> bloquesCayendo;  // lista de bloques cayendo en este momento

// Las 6 direcciones cardinales del espacio 3D
static const glm::ivec3 DIRS6[6] = {
    {1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}
};

// =============================================================================
//  TIEMPO
// =============================================================================

double tiempoActual = 0.0;   // tiempo en segundos desde que arranco GLFW
double tiempoAnterior = 0.0;   // tiempo del frame anterior
double lapsoTime = 0.0;   // diferencia entre frames (delta time), clave para movimiento suave
int contadorFPS = 0;     // frames dibujados en el segundo actual

// =============================================================================
//  DIA / NOCHE
// =============================================================================

bool esDeDia = true;  // controla la textura del cielo y la intensidad de la luz ambiente

// Variables: evitan que una tecla se active varias veces por estar pulsada
bool teclaFPresionada = false;
bool teclaCPresionada = false;
bool teclaZPresionada = false;
bool teclaXPresionada = false;

// =============================================================================
//  CAMARAS
//  Modo 0 = orbital: gira alrededor de la ciudad con coordenadas esfericas
//  Modo 1 = primera persona: te mueves por la ciudad
// =============================================================================

int modoCamara = 0;

// Camara orbital: alpha = angulo horizontal, beta = angulo vertical, dist = radio
float alpha = 0.3f;
float beta = 0.4f;
float distCamara = 40.0f;

// Camara primera persona: posicion en el mundo + angulos de rotacion de la vista
glm::vec3 posicionFPS = { 5.0f, 3.0f, 15.0f };
float yawFPS = -90.0f;   // rotacion horizontal de la vista (grados)
float pitchFPS = -10.0f;   // inclinacion vertical de la vista (grados)
glm::vec3 frenteFPS = { 0.0f, 0.0f, -1.0f };  // vector que apunta hacia donde miras

glm::vec3 posicionCamara = glm::vec3(0.0f, 10.0f, 0.0f);  // posicion actual (cualquier modo)

static const float VEL_ORBITAL = 1.0f; // rad/s para rotar la camara orbital
static const float VEL_FPS = 6.0f;   // unidades/s para moverse en FPS
static const float VEL_GIRO = 60.0f;  // grados/s para girar la vista FPS

// =============================================================================
//  SHADERS
//  Vertex shader: calcula donde va cada vertice en pantalla.
//  Fragment shader: calcula el color de cada pixel.
// =============================================================================

GLuint shaderPrograma = 0;  // shader principal: Phong + texturas + luces puntuales + AO
GLuint shaderSky = 0;  // shader del cielo: proyeccion esferica, sin iluminacion

// =============================================================================
//  VAOs / VBOs
// =============================================================================

GLuint VAOcubo = 0, VBOcubo = 0;  // geometria del cubo, compartida por todos los bloques
GLuint VBO_ao = 0;  // VBO separado para los valores de AO (se actualiza dinamicamente)
GLuint VAOsky = 0, VBOsky = 0;  // geometria de la esfera del cielo
GLsizei numVertsSky = 0; // numero de vertices de la esfera

// =============================================================================
//  TEXTURAS
//  Cada tipo de bloque tiene la suya; los emisivos no necesitan (valor 0).
// =============================================================================

GLuint texturaPorTipo[NUM_TIPOS];  // una textura por cada tipo de bloque
GLuint texCieloDia = 0; // textura del cielo de dia
GLuint texCieloNoche = 0; // textura del cielo de noche

// =============================================================================
//  UNIFORMS
//  Un uniform es una variable que enviamos al shader cada frame, y del que guardamos su "location" (identificador numerico) para no buscarlo cada vez.
// =============================================================================

static GLint locUsarTextura = -1;  // 1 = usar textura, 0 = usar colorObj plano
static GLint locTextura = -1;  // indice de la unidad de textura activa (siempre 0)
static GLint locColorObj = -1;  // color solido (cuando no hay textura)
static GLint locEsEmisivo = -1;  // 1 = el bloque emite luz propia, 0 = recibe luz
static GLint locColorEmisivo = -1;  // color que emite el bloque emisivo
static GLint locModelLoc = -1;  // matriz Mmodel: donde esta y como esta orientado el objeto
static GLint locLuzDir = -1;  // direccion de la luz solar (vector normalizado)
static GLint locAmbiente = -1;  // intensidad de la luz ambiente (0.40 dia, 0.03 noche)
static GLint locViewPos = -1;  // posicion de la camara (necesaria para el calculo especular)

// Arrays de uniforms para las MAX_LUCES fuentes de luz puntual
static GLint locLuzPos[MAX_LUCES], locLuzColor[MAX_LUCES];
static GLint locLuzRadio[MAX_LUCES], locLuzActiva[MAX_LUCES];

// =============================================================================
//  AMBIENT OCCLUSION (AO)
//  El AO oscurece ligeramente los vertices que tienen bloques vecinos muy cerca.
//  Formula: AO = 1.0 - 0.10 * numero_de_vecinos  ->  rango [0.7, 1.0]
//  Para cada vertice miramos 3 posiciones adyacentes; si hay bloque, oscurecemos.
// =============================================================================

std::vector<float> bufferAO;  // un float por vertice (36 vertices * numero de bloques)

// Tabla precalculada: para cada uno de los 36 vertices del cubo,
// los 3 offsets de vecinos que influyen en su occlusion
static const glm::ivec3 AO_OFFSETS[36][3] = {
    {{-1,-1,-1},{0,-1,-1},{-1,0,-1}}, {{1,-1,-1},{0,-1,-1},{1,0,-1}},
    {{1,1,-1},{0,1,-1},{1,0,-1}},     {{1,1,-1},{0,1,-1},{1,0,-1}},
    {{-1,1,-1},{0,1,-1},{-1,0,-1}},   {{-1,-1,-1},{0,-1,-1},{-1,0,-1}},
    {{-1,-1,1},{0,-1,1},{-1,0,1}},    {{1,-1,1},{0,-1,1},{1,0,1}},
    {{1,1,1},{0,1,1},{1,0,1}},        {{1,1,1},{0,1,1},{1,0,1}},
    {{-1,1,1},{0,1,1},{-1,0,1}},      {{-1,-1,1},{0,-1,1},{-1,0,1}},
    {{-1,1,1},{-1,0,1},{-1,1,0}},     {{-1,1,-1},{-1,0,-1},{-1,1,0}},
    {{-1,-1,-1},{-1,0,-1},{-1,-1,0}}, {{-1,-1,-1},{-1,0,-1},{-1,-1,0}},
    {{-1,-1,1},{-1,0,1},{-1,-1,0}},   {{-1,1,1},{-1,0,1},{-1,1,0}},
    {{1,1,1},{1,0,1},{1,1,0}},        {{1,1,-1},{1,0,-1},{1,1,0}},
    {{1,-1,-1},{1,0,-1},{1,-1,0}},    {{1,-1,-1},{1,0,-1},{1,-1,0}},
    {{1,-1,1},{1,0,1},{1,-1,0}},      {{1,1,1},{1,0,1},{1,1,0}},
    {{-1,-1,-1},{0,-1,-1},{-1,-1,0}}, {{1,-1,-1},{0,-1,-1},{1,-1,0}},
    {{1,-1,1},{0,-1,1},{1,-1,0}},     {{1,-1,1},{0,-1,1},{1,-1,0}},
    {{-1,-1,1},{0,-1,1},{-1,-1,0}},   {{-1,-1,-1},{0,-1,-1},{-1,-1,0}},
    {{-1,1,-1},{0,1,-1},{-1,1,0}},    {{1,1,-1},{0,1,-1},{1,1,0}},
    {{1,1,1},{0,1,1},{1,1,0}},        {{1,1,1},{0,1,1},{1,1,0}},
    {{-1,1,1},{0,1,1},{-1,1,0}},      {{-1,1,-1},{0,1,-1},{-1,1,0}},
};

// =============================================================================
//  crearVAOcubo()
//  Define la geometria del cubo centrado en el origen.
//  Todos los bloques del mundo reutilizan este mismo VAO; solo cambia la matriz Mmodel (translate) para posicionarlos en distintos lugares.
//
//  Cada vertice tiene 8 floats: posicion(3) + normal(3) + coordenadas textura(2)
//  Las normales se usan para calcular la iluminacion Phong, las de textura se usan para saber que pixel de la textura mostrar en cada punto.
// =============================================================================
static void crearVAOcubo()
{
    float v[] = {
        // cara trasera (normal 0,0,-1)
        -0.5f,-0.5f,-0.5f, 0,0,-1, 0,0,  0.5f,-0.5f,-0.5f, 0,0,-1, 1,0,
         0.5f, 0.5f,-0.5f, 0,0,-1, 1,1,  0.5f, 0.5f,-0.5f, 0,0,-1, 1,1,
        -0.5f, 0.5f,-0.5f, 0,0,-1, 0,1, -0.5f,-0.5f,-0.5f, 0,0,-1, 0,0,
        // cara delantera (normal 0,0,+1)
        -0.5f,-0.5f, 0.5f, 0,0,1, 0,0,   0.5f,-0.5f, 0.5f, 0,0,1, 1,0,
         0.5f, 0.5f, 0.5f, 0,0,1, 1,1,   0.5f, 0.5f, 0.5f, 0,0,1, 1,1,
        -0.5f, 0.5f, 0.5f, 0,0,1, 0,1,  -0.5f,-0.5f, 0.5f, 0,0,1, 0,0,
        // cara izquierda (normal -1,0,0)
        -0.5f, 0.5f, 0.5f,-1,0,0, 1,1,  -0.5f, 0.5f,-0.5f,-1,0,0, 0,1,
        -0.5f,-0.5f,-0.5f,-1,0,0, 0,0,  -0.5f,-0.5f,-0.5f,-1,0,0, 0,0,
        -0.5f,-0.5f, 0.5f,-1,0,0, 1,0,  -0.5f, 0.5f, 0.5f,-1,0,0, 1,1,
        // cara derecha (normal +1,0,0)
         0.5f, 0.5f, 0.5f, 1,0,0, 1,1,   0.5f, 0.5f,-0.5f, 1,0,0, 0,1,
         0.5f,-0.5f,-0.5f, 1,0,0, 0,0,   0.5f,-0.5f,-0.5f, 1,0,0, 0,0,
         0.5f,-0.5f, 0.5f, 1,0,0, 1,0,   0.5f, 0.5f, 0.5f, 1,0,0, 1,1,
         // cara inferior (normal 0,-1,0)
         -0.5f,-0.5f,-0.5f, 0,-1,0, 0,1,  0.5f,-0.5f,-0.5f, 0,-1,0, 1,1,
          0.5f,-0.5f, 0.5f, 0,-1,0, 1,0,  0.5f,-0.5f, 0.5f, 0,-1,0, 1,0,
         -0.5f,-0.5f, 0.5f, 0,-1,0, 0,0, -0.5f,-0.5f,-0.5f, 0,-1,0, 0,1,
         // cara superior (normal 0,+1,0)
         -0.5f, 0.5f,-0.5f, 0,1,0, 0,1,   0.5f, 0.5f,-0.5f, 0,1,0, 1,1,
          0.5f, 0.5f, 0.5f, 0,1,0, 1,0,   0.5f, 0.5f, 0.5f, 0,1,0, 1,0,
         -0.5f, 0.5f, 0.5f, 0,1,0, 0,0,  -0.5f, 0.5f,-0.5f, 0,1,0, 0,1,
    };

    glGenVertexArrays(1, &VAOcubo);  // reservar un VAO en la GPU
    glGenBuffers(1, &VBOcubo); // reservar un VBO en la GPU
    glBindVertexArray(VAOcubo); // activar el VAO (todo lo que hagamos queda registrado en el)
    glBindBuffer(GL_ARRAY_BUFFER, VBOcubo);  // activar el VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);  // subir los vertices a la GPU (no cambian)

    // Decirle al VAO como interpretar los datos del VBO:
    // location 0: posicion (3 floats, empieza en byte 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // location 1: normal (3 floats, empieza en byte 12)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // location 2: coordenadas de textura de textura (2 floats, empieza en byte 24)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // VBO separado para el AO: GL_DYNAMIC_DRAW porque cambia al modificar el mundo
    glGenBuffers(1, &VBO_ao);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_ao);
    glBufferData(GL_ARRAY_BUFFER, 5000 * VERTS_CUBO * sizeof(float), nullptr, GL_DYNAMIC_DRAW);  // espacio para 5000 bloques
    // location 3: valor de AO (1 float por vertice)
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(float), (void*)0);
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);  // desactivar VBO
    glBindVertexArray(0);              // desactivar VAO
}

// =============================================================================
//  crearVAOsky()
//  Construye una esfera. Solo guarda posiciones (3 floats/vertice); las coordenadas de texturas del cielo se calculan
//  en el fragment shader con proyeccion esferica.
// =============================================================================
static void crearVAOsky(int stacks = 32, int slices = 32, float radio = 300.0f)
{
    std::vector<float> verts;
    float pasoLat = PI / stacks; // angulo entre paralelos
    float pasoLon = 2.0f * PI / slices;  // angulo entre meridianos

    for (int i = 0; i < stacks; i++) {
        float phi0 = -PI / 2.0f + i * pasoLat; // latitud inferior del quad
        float phi1 = phi0 + pasoLat;   // latitud superior del quad
        for (int j = 0; j < slices; j++) {
            float theta0 = j * pasoLon; // longitud izquierda del quad
            float theta1 = theta0 + pasoLon;  // longitud derecha

            // Convierte angulos esfericos a coordenadas cartesianas XYZ
            auto esf = [&](float ph, float th)->glm::vec3 {
                return { cosf(ph) * cosf(th) * radio, sinf(ph) * radio, cosf(ph) * sinf(th) * radio };
            };

            glm::vec3 a = esf(phi0, theta0), b = esf(phi1, theta0);
            glm::vec3 c = esf(phi1, theta1), d = esf(phi0, theta1);

            // Cada quad de la esfera se divide en 2 triangulos
            verts.insert(verts.end(), { a.x,a.y,a.z, b.x,b.y,b.z, c.x,c.y,c.z });  // triangulo 1
            verts.insert(verts.end(), { a.x,a.y,a.z, c.x,c.y,c.z, d.x,d.y,d.z });  // triangulo 2
        }
    }

    numVertsSky = (GLsizei)(verts.size() / 3);  // total de vertices (3 floats cada uno)

    glGenVertexArrays(1, &VAOsky); glGenBuffers(1, &VBOsky);
    glBindVertexArray(VAOsky);
    glBindBuffer(GL_ARRAY_BUFFER, VBOsky);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);

    // Solo location 0 (posicion), la esfera no necesita normales ni coordenadas de texturas aqui
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    skySphere.VAO = VAOsky;
    skySphere.num_vert = numVertsSky;
}

// Crea toda la geometria necesaria antes de empezar el bucle de render
void crearGeometria() { 
    crearVAOcubo(); 
    crearVAOsky(); 
}

// =============================================================================
//  cargarTextura()
//  Si el archivo no existe, genera una textura de error para que el error sea visible sin que el programa no se ejecute.
// =============================================================================
unsigned int cargarTextura(const char* ruta)
{
    unsigned int id;
    glGenTextures(1, &id); // reservar un identificador de textura en la GPU
    glBindTexture(GL_TEXTURE_2D, id); // activar esa textura para configurarla

    // Comportamiento cuando las coordenadas de texturas salen del rango [0,1]: repetir la imagen
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Filtro con mipmap para cuando el bloque se ve de lejos (evita aliasing)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    // Filtro bilineal cuando el bloque se ve de cerca
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int ancho, alto, canales;
    stbi_set_flip_vertically_on_load(1); // OpenGL tiene Y invertido respecto a PNG/JPG
    unsigned char* datos = stbi_load(ruta, &ancho, &alto, &canales, 0);  // cargar imagen en RAM

    if (datos) {
        GLenum fmt = (canales == 4) ? GL_RGBA : GL_RGB;  // PNG tiene alpha (4 canales), JPG no
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, ancho, alto, 0, fmt, GL_UNSIGNED_BYTE, datos);  // subir a GPU
        glGenerateMipmap(GL_TEXTURE_2D);  // generar versiones reducidas automaticamente (para lejos)
        printf("Textura: %s (%dx%d, %dch)\n", ruta, ancho, alto, canales);
    }
    else {
        // Textura de error: cuadro para que se vea el fallo facilmente
        unsigned char color[] = { 255,0,255,255, 0,0,0,255, 0,0,0,255, 255,0,255,255 };
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, color);
        printf("AVISO: no encontrada: %s\n", ruta);
    }

    stbi_image_free(datos); // liberar la copia en RAM (ya esta en la GPU)
    glBindTexture(GL_TEXTURE_2D, 0);  // desactivar la textura
    return id;
}

// =============================================================================
//  cargarTodasLasTexturas()
//  Los tipos emisivos (LUZ_BLANCA y LUZ_NAR) no necesitan textura (id=0).
// =============================================================================
void cargarTodasLasTexturas()
{
    texturaPorTipo[TIPO_ASFALTO] = cargarTextura("tex_asfalto.jpg");
    texturaPorTipo[TIPO_FACHADA] = cargarTextura("tex_fachada.jpg");
    texturaPorTipo[TIPO_ACERA] = cargarTextura("tex_acera.jpg");
    texturaPorTipo[TIPO_PIEDRA] = cargarTextura("tex_piedra.jpg");
    texturaPorTipo[TIPO_METAL] = cargarTextura("tex_metal.jpeg");
    texturaPorTipo[TIPO_CRISTAL] = cargarTextura("tex_cristal.png");
    texturaPorTipo[TIPO_LUZ_BLANCA] = 0;  // emisivos: no tienen textura, solo color
    texturaPorTipo[TIPO_LUZ_NAR] = 0;
    texCieloDia = cargarTextura("tex_cielo_dia.jpg");
    texCieloNoche = cargarTextura("tex_cielo_noche.jpg");
}

// =============================================================================
//  OPERACIONES
// =============================================================================

// Devuelve true si existe un bloque en la celda (x,y,z)
bool hayBloque(int x, int y, int z)
{
    return mundoMap.count(glm::ivec3(x, y, z)) > 0;
}

// Coloca un bloque de tipo 'tipo' en la celda (x,y,z)
// Si ya habia uno, no hace nada (no se pueden duplicar)
void colocarBloque(int x, int y, int z, int tipo)
{
    glm::ivec3 pos(x, y, z);
    if (mundoMap.count(pos)) return; // ya existe, ignorar
    mundoMap[pos] = tipo; // registrar en el mapa para busqueda rapida
    mundoArray.push_back({ pos, tipo }); // agregar a la lista para iterar al dibujar
    mundoCambiadoAO = true;   // el mundo cambio -> recalcular AO en el proximo frame
}

// Quita el bloque que hay en (x,y,z), si existe
void quitarBloque(int x, int y, int z)
{
    glm::ivec3 pos(x, y, z);
    if (!mundoMap.count(pos)) return;  // no habia bloque, ignorar
    mundoMap.erase(pos); // borrar del mapa
    for (int i = 0; i < (int)mundoArray.size(); i++) {
        if (mundoArray[i].pos == pos) {
            mundoArray[i] = mundoArray.back();  // poner el ultimo elemento en este hueco
            mundoArray.pop_back();  // eliminar el ultimo (ahora duplicado)
            break;
        }
    }
    mundoCambiadoAO = true;
}

// =============================================================================
//  recalcularAO()
//  Solo se ejecuta cuando mundoCambiadoAO==true.
//  Para cada vertice de cada bloque, cuenta cuantos de sus 3 vecinos tienen bloque y oscurece el vertice proporcionalmente.
// =============================================================================
void recalcularAO()
{
    if (!mundoCambiadoAO) return;  // sin cambios, no recalcular (optimizacion)
    mundoCambiadoAO = false;

    bufferAO.clear();
    bufferAO.reserve(mundoArray.size() * VERTS_CUBO);  // reservar memoria

    for (auto& e : mundoArray) {  // para cada bloque del mundo
        for (int v = 0; v < VERTS_CUBO; v++) { // para cada uno de sus 36 vertices
            int n = 0;
            for (int k = 0; k < 3; k++) // mirar los 3 vecinos relevantes de este vertice
                if (hayBloque(e.pos.x + AO_OFFSETS[v][k].x,
                    e.pos.y + AO_OFFSETS[v][k].y,
                    e.pos.z + AO_OFFSETS[v][k].z)) n++;
            bufferAO.push_back(1.0f - 0.10f * n);  // 0 vecinos=1.0 (sin sombra), 3 vecinos=0.7
        }
    }

    // Subir el buffer actualizado a la GPU (glBufferSubData actualiza sin reasignar)
    glBindVertexArray(VAOcubo);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_ao);
    glBufferSubData(GL_ARRAY_BUFFER, 0, bufferAO.size() * sizeof(float), bufferAO.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// =============================================================================
//  raycastMundo()
//  Lanza un rayo desde la camara hacia donde apunta la vista.
//  Devuelve:
//    cx,cy,cz = celda donde hay bloque (para quitarlo con X)
//    ax,ay,az = celda vacia justo antes del bloque (para colocar con Z)
// =============================================================================
bool raycastMundo(int& cx, int& cy, int& cz, int& ax, int& ay, int& az)
{
    glm::vec3 origen, dir;
    if (modoCamara == 0) {
        // En camara orbital el rayo sale desde la posicion de la camara hacia el centro
        origen = glm::vec3(distCamara * cosf(beta) * sinf(alpha),
            distCamara * sinf(beta),
            distCamara * cosf(beta) * cosf(alpha));
        dir = glm::normalize(-origen);  // apunta al origen (centro de la ciudad)
    }
    else {
        origen = posicionFPS;
        dir = glm::normalize(frenteFPS);  // apunta hacia donde mira el jugador
    }

    const float DT = 0.05f;  // paso del rayo (cuanto avanza cada iteracion)
    const float MAX_D = 25.0f;  // distancia maxima de alcance

    // Celda de inicio (convertir posicion continua a celda entera con floor)
    ax = (int)floorf(origen.x);
    ay = (int)floorf(origen.y);
    az = (int)floorf(origen.z);

    for (float t = DT; t < MAX_D; t += DT) {
        glm::vec3 p = origen + dir * t; // punto actual del rayo
        int bx = (int)floorf(p.x), by = (int)floorf(p.y), bz = (int)floorf(p.z);
        if (hayBloque(bx, by, bz)) { cx = bx; cy = by; cz = bz; return true; }  // impacto
        ax = bx; ay = by; az = bz;  // guardar celda anterior (donde se colocaria el bloque)
    }
    return false;  // sin impacto
}

// =============================================================================
//  FAROLAS DECORATIVAS
//  Son dibujadas con glm::scale para estirar el cubo unitario en forma de poste y cabeza.
// =============================================================================
static const int NUM_FAROLAS = 10;
struct PosFarola { int x, z; };  // solo necesitamos X y Z (siempre en el suelo)

PosFarola posicionFarolas[NUM_FAROLAS] = {
    { -8,-14}, { 13,-14}, {-14, 13}, { 13, 13},  // esquinas del suelo
    { -7,  0}, {  5,  0}, // franja central
    {  3,-10}, { -7,-10},  // zona norte
    {  5,  9}, { -8,  3}  // zona sur
};

// =============================================================================
//  actualizarGravedad()
//
//  deteccion de bloques flotantes:
//    1. Poner en la cola todos los bloques que tocan el suelo (y==0).
//    2. Expandir a sus 6 vecinos que existan en el mundo y no esten marcados.
//    3. Los bloques no marcados al final estan flotando -> caen.
//
//  movimiento con cinematica de caida libre:
//    velocidadY += G * dt   (G = -9.8 unidades/s^2)
//    posY += velocidadY * dt
// =============================================================================
void actualizarGravedad()
{
    const float G = -9.8f; // aceleracion gravitatoria
    float dt = (float)lapsoTime;

    // La deteccion solo se hace cuando el mundo acaba de cambiar
    if (mundoCambiadoAO) {
        std::unordered_map<glm::ivec3, bool, IVec3Hash> anclado;  // bloques alcanzados
        std::vector<glm::ivec3> cola;  // cola

        //se hace con todos los bloques que estan en el suelo (y==0)
        for (auto& e : mundoArray) {
            if (e.pos.y == 0) {
                anclado[e.pos] = true;
                cola.push_back(e.pos);
            }
        }

        //cada bloque anclado ancla a sus vecinos
        for (int i = 0; i < (int)cola.size(); i++) {
            glm::ivec3 actual = cola[i];
            for (auto& d : DIRS6) {
                glm::ivec3 vecino = actual + d;
                if (mundoMap.count(vecino) && !anclado.count(vecino)) {
                    anclado[vecino] = true;
                    cola.push_back(vecino);  // agregar a la cola para seguir expandiendo
                }
            }
        }

        // Recopilar los bloques no alcanzados (estan flotando)
        std::vector<glm::ivec3> aEliminar;
        for (auto& e : mundoArray) {
            if (e.pos.y <= 0) continue;  // el suelo nunca cae
            if (!anclado.count(e.pos)) // no fue alcanzado = flota
                aEliminar.push_back(e.pos);
        }

        // Lanzar cada bloque flotante: crear entrada en bloquesCayendo y borrar del mundo
        for (auto& pos : aEliminar) {
            int tipo = mundoMap[pos];
            bloquesCayendo.push_back({ pos, tipo, (float)pos.y, 0.0f });  // velocidad inicial 0
            mundoMap.erase(pos);
            for (int i = 0; i < (int)mundoArray.size(); i++) {
                if (mundoArray[i].pos == pos) {
                    mundoArray[i] = mundoArray.back();
                    mundoArray.pop_back();
                    break;
                }
            }
        }
    }

    // Mover cada bloque que esta cayendo (cinematica de caida libre)
    for (int j = (int)bloquesCayendo.size() - 1; j >= 0; j--) {
        bloquesCayendo[j].velocidadY += G * dt; // acumular velocidad (se hace negativa)
        bloquesCayendo[j].posY += bloquesCayendo[j].velocidadY * dt;  // bajar la posicion
        if (bloquesCayendo[j].posY <= 0.0f) { // llego al suelo: desaparecer
            bloquesCayendo[j] = bloquesCayendo.back();
            bloquesCayendo.pop_back();
        }
    }
}

// =============================================================================
//  generarMundoInicial()
//  Construye la ciudad al arrancar: suelo 30x30 + 6 edificios + elementos de metal y luz.
// =============================================================================
void generarMundoInicial()
{
    // Suelo 30x30: borde exterior de acera, interior de asfalto
    for (int x = -15; x <= 14; x++)
        for (int z = -15; z <= 14; z++) {
            bool esBorde = (x <= -14 || x >= 13 || z <= -14 || z >= 13);
            colocarBloque(x, 0, z, esBorde ? TIPO_ACERA : TIPO_ASFALTO);
        }

    // ---- EDIFICIO 1 ----
    // Planta baja (y 1-6): solo las 4 paredes exteriores, hueco por dentro

    for (int y = 1; y <= 6; y++)
        for (int bx = -14; bx <= -9; bx++)
            for (int bz = -14; bz <= -9; bz++)
                if (bx == -14 || bx == -9 || bz == -14 || bz == -9)  // solo perimetro
                    colocarBloque(bx, y, bz, TIPO_FACHADA);

    // Techo de la planta baja (capa solida)
    for (int bx = -14; bx <= -9; bx++)
        for (int bz = -14; bz <= -9; bz++)
            colocarBloque(bx, 7, bz, TIPO_FACHADA);

    // Torre superior mas estrecha (y 8-14)
    for (int y = 8; y <= 14; y++)
        for (int bx = -13; bx <= -10; bx++)
            for (int bz = -13; bz <= -10; bz++)
                if (bx == -13 || bx == -10 || bz == -13 || bz == -10)
                    colocarBloque(bx, y, bz, TIPO_FACHADA);

    // Techo de la torre
    for (int bx = -13; bx <= -10; bx++)
        for (int bz = -13; bz <= -10; bz++)
            colocarBloque(bx, 15, bz, TIPO_FACHADA);

    // Antena de metal con luz en la punta
    for (int y = 16; y <= 18; y++) colocarBloque(-11, y, -11, TIPO_METAL);
    colocarBloque(-11, 19, -11, TIPO_LUZ_BLANCA);

    // ---- EDIFICIO 2 ----
    for (int y = 1; y <= 20; y++)
        for (int bx = 10; bx <= 12; bx++)
            for (int bz = -14; bz <= -12; bz++)
                colocarBloque(bx, y, bz, TIPO_FACHADA);
    // Neon naranja en fachada sur cada 4 plantas
    for (int y = 4; y <= 16; y += 4) {
        colocarBloque(10, y, -11, TIPO_LUZ_NAR);
        colocarBloque(11, y, -11, TIPO_LUZ_NAR);
        colocarBloque(12, y, -11, TIPO_LUZ_NAR);
    }
    colocarBloque(11, 21, -13, TIPO_METAL);  // remate metalico en la cima

    // ---- EDIFICIO 3 ----
    // Planta baja (y 1-6): 7x6 bloques, solo perimetro

    for (int y = 1; y <= 6; y++)
        for (int bx = 7; bx <= 13; bx++)
            for (int bz = -5; bz <= 0; bz++)
                if (bx == 7 || bx == 13 || bz == -5 || bz == 0)
                    colocarBloque(bx, y, bz, TIPO_FACHADA);
    for (int bx = 7; bx <= 13; bx++) {
        for (int bz = -5; bz <= 0; bz++) {
            colocarBloque(bx, 7, bz, TIPO_FACHADA);
        }
    }

    // Planta superior mas estrecha (y 8-11)
    for (int y = 8; y <= 11; y++)
        for (int bx = 8; bx <= 12; bx++)
            for (int bz = -4; bz <= -1; bz++)
                if (bx == 8 || bx == 12 || bz == -4 || bz == -1)
                    colocarBloque(bx, y, bz, TIPO_FACHADA);
    for (int bx = 8; bx <= 12; bx++) {
        for (int bz = -4; bz <= -1; bz++) {
            colocarBloque(bx, 12, bz, TIPO_FACHADA);
        }
    }
    // Luces y metal en azoteas
    for (int bx = 9; bx <= 11; bx += 2) {
        colocarBloque(bx, 12, -2, TIPO_LUZ_BLANCA);
    }
    for (int bx = 8; bx <= 12; bx += 2) {
        colocarBloque(bx, 7, -4, TIPO_METAL);
    }

    // ---- EDIFICIO 4----
    // Rama principal
    for (int y = 1; y <= 9; y++)
        for (int bx = -6; bx <= 0; bx++)
            for (int bz = 7; bz <= 11; bz++)
                if (bx == -6 || bx == 0 || bz == 7 || bz == 11)
                    colocarBloque(bx, y, bz, TIPO_FACHADA);
    for (int bx = -6; bx <= 0; bx++) {
        for (int bz = 7; bz <= 11; bz++) {
            colocarBloque(bx, 10, bz, TIPO_FACHADA);
        }
    }

    // Extension hacia el sur
    for (int y = 1; y <= 5; y++) {
        for (int bx = -6; bx <= -4; bx++) {
            for (int bz = 12; bz <= 13; bz++) {
                colocarBloque(bx, y, bz, TIPO_FACHADA);
            }
        }
    }
    for (int bx = -6; bx <= -4; bx++) {
        for (int bz = 12; bz <= 13; bz++) {
            colocarBloque(bx, 6, bz, TIPO_FACHADA);
        }
    }
    // Neon en fachada exterior
    for (int y = 2; y <= 8; y += 3) {
        colocarBloque(-5, y, 12, TIPO_LUZ_NAR);
        colocarBloque(-4, y, 12, TIPO_LUZ_NAR);
    }

    // ---- EDIFICIO 5 ----
    // Base
    for (int y = 1; y <= 4; y++) {
        for (int bx = -14; bx <= -10; bx++) {
            for (int bz = 8; bz <= 12; bz++) {
                if (bx == -14 || bx == -10 || bz == 8 || bz == 12) {
                    colocarBloque(bx, y, bz, TIPO_FACHADA);
                }
            }
        }
    }
    for (int bx = -14; bx <= -10; bx++) {
        for (int bz = 8; bz <= 12; bz++) {
            colocarBloque(bx, 5, bz, TIPO_FACHADA);
        }
    }
    // Torre central 3x3 (y 6-13)
    for (int y = 6; y <= 13; y++) {
        for (int bx = -13; bx <= -11; bx++) {
            for (int bz = 9; bz <= 11; bz++) {
                if (bx == -13 || bx == -11 || bz == 9 || bz == 11) {
                    colocarBloque(bx, y, bz, TIPO_FACHADA);
                }
            }
        }
    }
    for (int bx = -13; bx <= -11; bx++) {
        for (int bz = 9; bz <= 11; bz++) {
            colocarBloque(bx, 14, bz, TIPO_FACHADA);
        }
    }
    colocarBloque(-12, 15, 10, TIPO_LUZ_BLANCA); // luz en la cima
    for (int bx = -13; bx <= -11; bx++) {
        colocarBloque(bx, 5, 8, TIPO_METAL);  // metal decorativo
    }

    // ---- EDIFICIO 6 ----
    for (int y = 1; y <= 4; y++) {
        for (int bx = -3; bx <= 4; bx++) {
            for (int bz = -7; bz <= -3; bz++) {
                if (bx == -3 || bx == 4 || bz == -7 || bz == -3) {
                    colocarBloque(bx, y, bz, TIPO_FACHADA);
                }
            }
        }
    }
    for (int bx = -3; bx <= 4; bx++) {
        for (int bz = -7; bz <= -3; bz++) {
            colocarBloque(bx, 5, bz, TIPO_FACHADA);
        }
    }
    // Metal y luces en la azotea
    for (int bx = -2; bx <= 3; bx += 2) {
        colocarBloque(bx, 5, -5, TIPO_METAL);
    }
    colocarBloque(0, 5, -5, TIPO_LUZ_BLANCA);
    colocarBloque(2, 5, -5, TIPO_LUZ_BLANCA);

    // Detalles de metal en azoteas de varios edificios (visibles desde arriba)
    for (int bx = -13; bx <= -10; bx++) {
        colocarBloque(bx, 7, -13, TIPO_METAL);
    }
    colocarBloque(7, 7, -5, TIPO_METAL);
    colocarBloque(13, 7, -5, TIPO_METAL);

    mundoCambiadoAO = true;  // forzar recalculo de AO al arrancar
    printf("Mundo generado: %d bloques\n", (int)mundoArray.size());
}

// =============================================================================
//  tiempo()
//  Calcula el delta time (tiempo entre frames) y muestra los FPS en consola.
// =============================================================================
void tiempo()
{
    tiempoActual = glfwGetTime();  // segundos desde que arranco GLFW
    lapsoTime = tiempoActual - tiempoAnterior;  // tiempo del frame actual
    tiempoAnterior = tiempoActual;
    contadorFPS++;

    static double acum = 0;
    acum += lapsoTime;
    if (acum >= 1.0) {  // mostrar estadisticas una vez por segundo
        printf("FPS:%d | Cam:%s | [%d]%s | Bloques:%d | Cayendo:%d | %s\n",
            contadorFPS, modoCamara == 0 ? "ORBITAL" : "FPS",
            tipoSeleccionado + 1, NOMBRES_TIPO[tipoSeleccionado],
            (int)mundoArray.size(), (int)bloquesCayendo.size(),
            esDeDia ? "DIA" : "NOCHE");
        contadorFPS = 0; acum = 0;
    }
}

// =============================================================================
//  CAMARAS
// =============================================================================

// Calcula la posicion cartesiana de la camara orbital a partir de sus angulos esfericos
// x = r*cos(beta)*sin(alpha)
// y = r*sin(beta)
// z = r*cos(beta)*cos(alpha)
glm::vec3 obtenerPosCamaraOrbital()
{
    return glm::vec3(
        distCamara * cosf(beta) * sinf(alpha),
        distCamara * sinf(beta),
        distCamara * cosf(beta) * cosf(alpha)
    );
}

// Configura la camara orbital: calcula view y projection y las sube al shader
void setupCamaraOrbital(unsigned int viewLoc, unsigned int projLoc)
{
    posicionCamara = obtenerPosCamaraOrbital();
    glm::mat4 proj = glm::perspective(glm::radians(60.0f), (float)ANCHO_VENTANA / ALTO_VENTANA, 0.1f, 600.0f);
    glm::mat4 view = glm::lookAt(posicionCamara, glm::vec3(0, 2, 0), glm::vec3(0, 1, 0));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proj));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

// Configura la camara primera persona: calcula el vector frente a partir de yaw y pitch
// yaw = rotacion horizontal, pitch = inclinacion vertical
void setupCamaraFPS(unsigned int viewLoc, unsigned int projLoc)
{
    // Convertir yaw/pitch (angulos en grados) a vector de direccion
    frenteFPS.x = cosf(glm::radians(yawFPS)) * cosf(glm::radians(pitchFPS));
    frenteFPS.y = sinf(glm::radians(pitchFPS));
    frenteFPS.z = sinf(glm::radians(yawFPS)) * cosf(glm::radians(pitchFPS));
    frenteFPS = glm::normalize(frenteFPS);  // normalizar: que tenga longitud 1
    posicionCamara = posicionFPS;
    glm::mat4 proj = glm::perspective(glm::radians(75.0f), (float)ANCHO_VENTANA / ALTO_VENTANA, 0.05f, 600.0f);

    // La camara mira desde posicionFPS hacia posicionFPS+frenteFPS
    glm::mat4 view = glm::lookAt(posicionFPS, posicionFPS + frenteFPS, glm::vec3(0, 1, 0));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proj));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

// modo activo (se llama dos veces por frame: sky y shader principal)
void aplicarCamara(unsigned int viewLoc, unsigned int projLoc)
{
    if (modoCamara == 0) {
        setupCamaraOrbital(viewLoc, projLoc);
    }
    else {
        setupCamaraFPS(viewLoc, projLoc);
    }
}

// =============================================================================
//  processInput()
//  Lee el teclado cada frame y actualiza posicion/angulos de la camara.
// =============================================================================
void processInput(GLFWwindow* ventana)
{
    float dt = (float)lapsoTime;
    float velO = VEL_ORBITAL * dt;  // cuanto giramos la camara orbital este frame
    float velG = VEL_GIRO * dt;  // cuanto giramos la vista primera persona este frame
    float velM = VEL_FPS * dt;  // cuanto nos movemos en FPS este frame

    if (glfwGetKey(ventana, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(ventana, true);  // senal para salir del bucle principal
    }
    if (modoCamara == 0) {  // controles camara orbital
        if (glfwGetKey(ventana, GLFW_KEY_LEFT) == GLFW_PRESS) alpha -= velO;  // girar izquierda
        if (glfwGetKey(ventana, GLFW_KEY_RIGHT) == GLFW_PRESS) alpha += velO;  // girar derecha
        if (glfwGetKey(ventana, GLFW_KEY_UP) == GLFW_PRESS) beta = fminf(beta + velO, PI * 0.49f);  // subir (limite: casi cenital)
        if (glfwGetKey(ventana, GLFW_KEY_DOWN) == GLFW_PRESS) beta = fmaxf(beta - velO, 0.05f);    // bajar (limite: casi horizontal)
        if (glfwGetKey(ventana, GLFW_KEY_A) == GLFW_PRESS) alpha -= velO;  // mismo que flecha izq
        if (glfwGetKey(ventana, GLFW_KEY_D) == GLFW_PRESS) alpha += velO;  // mismo que flecha der
        if (glfwGetKey(ventana, GLFW_KEY_W) == GLFW_PRESS) distCamara = fmaxf(distCamara - velM * 5, 5.f);    // zoom in
        if (glfwGetKey(ventana, GLFW_KEY_S) == GLFW_PRESS) distCamara = fminf(distCamara + velM * 5, 120.f);  // zoom out
    }

    if (modoCamara == 1) {  // controles camara primera persona
        if (glfwGetKey(ventana, GLFW_KEY_LEFT) == GLFW_PRESS) yawFPS -= velG;  // girar vista izq
        if (glfwGetKey(ventana, GLFW_KEY_RIGHT) == GLFW_PRESS) yawFPS += velG;  // girar vista der
        if (glfwGetKey(ventana, GLFW_KEY_UP) == GLFW_PRESS) pitchFPS = fminf(pitchFPS + velG, 89.f);  // mirar arriba
        if (glfwGetKey(ventana, GLFW_KEY_DOWN) == GLFW_PRESS) pitchFPS = fmaxf(pitchFPS - velG, -89.f);  // mirar abajo

        // Recalcular frente antes de moverse para que el movimiento sea coherente con la vista
        frenteFPS.x = cosf(glm::radians(yawFPS)) * cosf(glm::radians(pitchFPS));
        frenteFPS.y = sinf(glm::radians(pitchFPS));
        frenteFPS.z = sinf(glm::radians(yawFPS)) * cosf(glm::radians(pitchFPS));
        frenteFPS = glm::normalize(frenteFPS);

        // Vector lateral = producto cruzado de frente con el eje Y global
        glm::vec3 derecha = glm::normalize(glm::cross(frenteFPS, glm::vec3(0, 1, 0)));

        if (glfwGetKey(ventana, GLFW_KEY_W) == GLFW_PRESS) posicionFPS += velM * frenteFPS;  // avanzar
        if (glfwGetKey(ventana, GLFW_KEY_S) == GLFW_PRESS) posicionFPS -= velM * frenteFPS;  // retroceder
        if (glfwGetKey(ventana, GLFW_KEY_A) == GLFW_PRESS) posicionFPS -= velM * derecha; // izquierda
        if (glfwGetKey(ventana, GLFW_KEY_D) == GLFW_PRESS) posicionFPS += velM * derecha; // derecha
        if (glfwGetKey(ventana, GLFW_KEY_Q) == GLFW_PRESS) posicionFPS.y -= velM;  // bajar
        if (glfwGetKey(ventana, GLFW_KEY_E) == GLFW_PRESS) posicionFPS.y += velM;  // subir
    }

    // Cambio de camara: solo se activa en el momento de pulsar, no mientras se mantiene
    if (glfwGetKey(ventana, GLFW_KEY_C) == GLFW_PRESS && !teclaCPresionada) {
        modoCamara = (modoCamara == 0) ? 1 : 0;
        printf("Camara: %s\n", modoCamara == 0 ? "ORBITAL" : "PRIMERA PERSONA");
        teclaCPresionada = true;
    }
    if (glfwGetKey(ventana, GLFW_KEY_C) == GLFW_RELEASE) teclaCPresionada = false;  // resetear

    // Seleccionar tipo de bloque con teclas 1-8
    for (int k = 0; k < NUM_TIPOS; k++) {
        if (glfwGetKey(ventana, GLFW_KEY_1 + k) == GLFW_PRESS) tipoSeleccionado = k;
    }

    // Colocar bloque (Z): raycast -> colocar en la celda vacia justo antes del impacto
    if (glfwGetKey(ventana, GLFW_KEY_Z) == GLFW_PRESS && !teclaZPresionada) {
        int cx, cy, cz, ax, ay, az;
        if (raycastMundo(cx, cy, cz, ax, ay, az) && !hayBloque(ax, ay, az) && ay >= 0) {
            colocarBloque(ax, ay, az, tipoSeleccionado);
            printf("Colocado (%d,%d,%d): %s\n", ax, ay, az, NOMBRES_TIPO[tipoSeleccionado]);
        }
        teclaZPresionada = true;
    }
    if (glfwGetKey(ventana, GLFW_KEY_Z) == GLFW_RELEASE) teclaZPresionada = false;

    // Quitar bloque (X): raycast -> quitar el bloque impactado
    if (glfwGetKey(ventana, GLFW_KEY_X) == GLFW_PRESS && !teclaXPresionada) {
        int cx, cy, cz, ax, ay, az;
        if (raycastMundo(cx, cy, cz, ax, ay, az)) {
            quitarBloque(cx, cy, cz);
            printf("Quitado (%d,%d,%d)\n", cx, cy, cz);
        }
        teclaXPresionada = true;
    }
    if (glfwGetKey(ventana, GLFW_KEY_X) == GLFW_RELEASE) {
        teclaXPresionada = false;
    }

    // Alternar dia/noche (F)
    if (glfwGetKey(ventana, GLFW_KEY_F) == GLFW_PRESS && !teclaFPresionada) {
        esDeDia = !esDeDia;
        teclaFPresionada = true;
        printf("Luz: %s\n", esDeDia ? "DIA" : "NOCHE");
    }
    if (glfwGetKey(ventana, GLFW_KEY_F) == GLFW_RELEASE) {
        teclaFPresionada = false;
    }
}

// =============================================================================
// TEXTURA
// =============================================================================

// Activa una textura en la unidad 0 y le dice al shader que la use
void activarTextura(unsigned int texID)
{
    glActiveTexture(GL_TEXTURE0); // seleccionar unidad de textura 0
    glBindTexture(GL_TEXTURE_2D, texID); // enlazar la imagen a esa unidad
    glUniform1i(locUsarTextura, 1); // decirle al shader: usa textura
    glUniform1i(locTextura, 0);  // la textura esta en la unidad 0
}

// Desactiva la textura activa; el shader usara colorObj como color plano
void desTextura()
{
    glBindTexture(GL_TEXTURE_2D, 0);  // desenlazar
    glUniform1i(locUsarTextura, 0);   // decirle al shader: usa colorObj
}

// =============================================================================
//  actualizarLucesPuntuales()
//  Rellena el array de luces del shader con:
//    1. Bloques emisivos del mundo (TIPO_LUZ_BLANCA y TIPO_LUZ_NAR)
//    2. Farolas decorativas (solo activas de noche)
// =============================================================================
void actualizarLucesPuntuales()
{
    int slot = 0;

    //bloques emisivos del mundo
    for (auto& e : mundoArray) {
        if (slot >= MAX_LUCES) break;
        if (e.tipo < TIPO_LUZ_BASE || e.tipo > TIPO_LUZ_NAR) continue;  // solo emisivos
        int idx = e.tipo - TIPO_LUZ_BASE;  // 0=blanca, 1=naranja
        glUniform1i(locLuzActiva[slot], 1);
        glUniform3f(locLuzPos[slot], e.pos.x + .5f, e.pos.y + .5f, e.pos.z + .5f);  // centro del bloque
        glUniform3f(locLuzColor[slot], COLOR_LUZ[idx].x, COLOR_LUZ[idx].y, COLOR_LUZ[idx].z);
        glUniform1f(locLuzRadio[slot], RADIO_LUZ[idx]);
        slot++;
    }

    //farolas decorativas (se apagan de dia)
    for (int f = 0; f < NUM_FAROLAS && slot < MAX_LUCES; f++) {
        if (esDeDia) {
            glUniform1i(locLuzActiva[slot], 0);  // apagada de dia
        }
        else {
            glUniform1i(locLuzActiva[slot], 1);
            glUniform3f(locLuzPos[slot], posicionFarolas[f].x + .5f, 4.5f, posicionFarolas[f].z + .5f);
            glUniform3f(locLuzColor[slot], 0.85f, 0.75f, 0.50f);  // blanco calido
            glUniform1f(locLuzRadio[slot], 8.0f);
        }
        slot++;
    }

    // Apagar todos los slots que no se han usado
    for (int i = slot; i < MAX_LUCES; i++) {
        glUniform1i(locLuzActiva[i], 0);
    }
}

// =============================================================================
//  dibujarSky()
//  Dibuja la esfera del cielo antes que todo lo demas.
// =============================================================================
void dibujarSky(unsigned int viewLoc, unsigned int projLoc)
{
    glUseProgram(shaderSky); // activar el shader del cielo
    glDepthMask(GL_FALSE); //no escribe en el depth buffer, asi nunca tapa nada.

    glm::vec3 posCam = (modoCamara == 0) ? obtenerPosCamaraOrbital() : posicionFPS;
    glm::mat4 M = glm::translate(glm::mat4(1.0f), posCam);  // centrar la esfera en la camara
    glUniformMatrix4fv(glGetUniformLocation(shaderSky, "Mmodel"), 1, GL_FALSE, glm::value_ptr(M));

    aplicarCamara(viewLoc, projLoc);  // subir matrices de camara al shader del cielo

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, esDeDia ? texCieloDia : texCieloNoche);  // elegir textura segun si es de dia o no
    glUniform1i(glGetUniformLocation(shaderSky, "texturaCielo"), 0);

    glBindVertexArray(VAOsky);
    glDrawArrays(GL_TRIANGLES, 0, numVertsSky);  // dibujar todos los triangulos de la esfera
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);  // restaurar escritura de profundidad para el resto
    glUseProgram(shaderPrograma);  // volver al shader principal
}

// =============================================================================
//  dibFarolas()
//  Cada farola tiene dos partes dibujadas con el cubo escalado:
//    - Poste: cubo estirado verticalmente (0.25 x 4.0 x 0.25), textura metal
//    - Cabeza: cubo aplanado (0.6 x 0.3 x 0.6), emisiva de noche / gris de dia
// =============================================================================
void dibFarolas()
{
    glBindVertexArray(VAOcubo);
    for (int f = 0; f < NUM_FAROLAS; f++) {
        float bx = posicionFarolas[f].x + .5f;  // centrar en la celda X
        float bz = posicionFarolas[f].z + .5f;  // centrar en la celda Z

        // -- Poste --
        glUniform1i(locEsEmisivo, 0);   // el poste recibe luz normal
        activarTextura(texturaPorTipo[TIPO_METAL]);
        glUniform3f(locColorObj, 1, 1, 1);  // blanco = neutro
        glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(bx, 2.0f, bz));
        M = glm::scale(M, glm::vec3(0.25f, 4.0f, 0.25f));  // estirar en Y para hacer el poste
        glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);

        // -- Cabeza de la farola --
        if (esDeDia) {
            glUniform1i(locEsEmisivo, 0);
            glUniform3f(locColorObj, 0.6f, 0.6f, 0.6f);  // gris apagado de dia
        }
        else {
            glUniform1i(locEsEmisivo, 1);  // de noche, brilla sola sin recibir luz
            glUniform3f(locColorEmisivo, COLOR_LUZ[0].x, COLOR_LUZ[0].y, COLOR_LUZ[0].z);
        }
        M = glm::translate(glm::mat4(1.0f), glm::vec3(bx, 4.2f, bz));  // encima del poste
        M = glm::scale(M, glm::vec3(0.6f, 0.3f, 0.6f));  // aplanar para simular capsula de luz
        glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    }
    glUniform1i(locEsEmisivo, 0);
    desTextura();
    glBindVertexArray(0);
}

// =============================================================================
//  dibujarMundo()
// =============================================================================
void dibujarMundo()
{
    glBindVertexArray(VAOcubo);
    glUniform1i(locEsEmisivo, 0);

    // ---- bloques opacos ----
    for (auto& e : mundoArray) {
        if (e.tipo == TIPO_CRISTAL) continue;  // el cristal no va aquí

        // Translate +0.5 para centrar el cubo en la celda entera
        glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(e.pos) + 0.5f);
        glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));

        if (e.tipo >= TIPO_LUZ_BASE && e.tipo <= TIPO_LUZ_NAR) {
            // Bloques emisivos: color plano sin calculo de iluminacion
            desTextura();
            glUniform1i(locEsEmisivo, 1);
            int idx = e.tipo - TIPO_LUZ_BASE;
            glUniform3f(locColorEmisivo, COLOR_LUZ[idx].x, COLOR_LUZ[idx].y, COLOR_LUZ[idx].z);
        }
        else {
            // Bloques normales: textura + iluminacion Phong
            glUniform1i(locEsEmisivo, 0);
            activarTextura(texturaPorTipo[e.tipo]);
            glUniform3f(locColorObj, 1, 1, 1);  // multiplicador blanco
        }
        glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    }

    // ---- bloques en caida libre ----
    // La unica diferencia es que usamos posY (decimal) en vez de pos.y (entero)
    glUniform1i(locEsEmisivo, 0);
    for (auto& bc : bloquesCayendo) {
        activarTextura(texturaPorTipo[bc.tipo]);
        glUniform3f(locColorObj, 1, 1, 1);

        // posY va bajando cada frame gracias a la cinematica de actualizarGravedad()
        glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(bc.posOriginal.x + 0.5f, bc.posY + 0.5f, bc.posOriginal.z + 0.5f));
        glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    }

    // ---- cristal semitransparente ----
    glDepthMask(GL_FALSE);  // no actualizar depth, lo que hay detras sigue siendo visible
    glUniform1i(locEsEmisivo, 0);
    activarTextura(texturaPorTipo[TIPO_CRISTAL]);
    glUniform3f(locColorObj, 1, 1, 1);
    for (auto& e : mundoArray) {
        if (e.tipo != TIPO_CRISTAL) continue;
        glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(e.pos) + 0.5f);
        glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    }
    glDepthMask(GL_TRUE);  // restaurar escritura de depth para el cursor y HUD

    glBindVertexArray(0);
    dibFarolas();  // farolas al final
    glUniform1i(locEsEmisivo, 0);
    desTextura();
}

// =============================================================================
//  dibujarCursor()
//  Dibuja un contorno en la celda donde se colocaria el bloque.
// =============================================================================
void dibujarCursor()
{
    int cx, cy, cz, ax, ay, az;
    if (!raycastMundo(cx, cy, cz, ax, ay, az)) {
        return;  // si no apunta a nada, no dibujar
    }

    glm::vec3 centro = glm::vec3(ax + .5f, ay + .5f, az + .5f);  // centro de la celda de colocacion
    glDisable(GL_DEPTH_TEST);  // dibujar encima de todo
    desTextura();
    glUniform1i(locEsEmisivo, 0);

    // Color del cursor segun el tipo seleccionado
    glm::vec3 col = (tipoSeleccionado == TIPO_LUZ_BLANCA) ? COLOR_LUZ[0] : (tipoSeleccionado == TIPO_LUZ_NAR) ? COLOR_LUZ[1] :
        glm::vec3(1, 1, 0);  // amarillo por defecto
    glUniform3fv(locColorObj, 1, glm::value_ptr(col));

    glm::mat4 M = glm::scale(glm::translate(glm::mat4(1.0f), centro), glm::vec3(1.02f));
    glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);  //solo aristas, sin relleno
    glLineWidth(2.0f);
    glBindVertexArray(VAOcubo);
    glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    glBindVertexArray(0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);  // restaurar modo relleno
    glEnable(GL_DEPTH_TEST);
}

// =============================================================================
//  dibujarHUD()
//  La barra de seleccion tiene 8 slots; el activo aparece mas grande.
//  esEmisivo=1 para que los colores sean exactos sin que la luz los afecte.
// =============================================================================
void dibujarHUD()
{
    glDisable(GL_DEPTH_TEST);  // el HUD siempre en primer plano

    // Matrices identidad: los vertices del cubo ya estan en [-1,1]
    glm::mat4 id = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(shaderPrograma, "Mview"), 1, GL_FALSE, glm::value_ptr(id));
    glUniformMatrix4fv(glGetUniformLocation(shaderPrograma, "Mproj"), 1, GL_FALSE, glm::value_ptr(id));
    glUniform1i(locEsEmisivo, 1);  // color exacto: la luz no afecta al HUD
    desTextura();

    // Color representativo de cada tipo en el HUD
    static const glm::vec3 coloresHUD[NUM_TIPOS] = {
        {0.30f,0.30f,0.30f}, // 0 Asfalto: gris oscuro
        {0.65f,0.55f,0.42f}, // 1 Fachada: beige
        {0.85f,0.80f,0.62f}, // 2 Acera: beige claro
        COLOR_LUZ[0], // 3 Luz Blanca
        COLOR_LUZ[1], // 4 Luz Naranja
        {0.60f,0.55f,0.45f}, // 5 Piedra: gris calido
        {0.60f,0.65f,0.70f}, // 6 Metal: gris azulado
        {0.35f,0.75f,0.95f}, // 7 Cristal: azul claro
    };

    float aw = 0.06f, ah = 0.085f, sep = 0.010f;  // ancho, alto y separacion de cada slot
    float totalAncho = NUM_TIPOS * (aw + sep) - sep;  // ancho total de la barra
    float inicioX = -totalAncho * 0.5f; // centrar horizontalmente
    float baseY = -0.90f;  // posicion vertical: cerca del borde inferior

    glBindVertexArray(VAOcubo);
    for (int i = 0; i < NUM_TIPOS; i++) {
        float cx = inicioX + i * (aw + sep) + aw * 0.5f;  // centro X del slot i
        float cy = baseY + ah * 0.5f;  // centro Y del slot
        bool sel = (i == tipoSeleccionado);
        float esc = sel ? 1.3f : 1.0f;  // el slot seleccionado se muestra mas grande

        glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(cx, cy, 0));
        M = glm::scale(M, glm::vec3(aw * esc, ah * esc, 0.01f));  // cubo aplanado en Z para el HUD 2D
        glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(M));

        if (sel) {
            // Marco blanco para el slot seleccionado
            glUniform3f(locColorEmisivo, 1, 1, 1);
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); glLineWidth(3.0f);
            glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }
        // Relleno del slot con el color del tipo
        glUniform3fv(locColorEmisivo, 1, glm::value_ptr(coloresHUD[i]));
        glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    }

    // cruz en el centro de la pantalla: dos cubos muy aplanados en cruz
    glUniform3f(locColorEmisivo, 1, 1, 1);
    glm::mat4 Mh = glm::scale(glm::mat4(1.0f), glm::vec3(0.03f, 0.003f, 0.01f));  // barra horizontal
    glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(Mh));
    glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);
    glm::mat4 Mv = glm::scale(glm::mat4(1.0f), glm::vec3(0.003f, 0.03f, 0.01f));  // barra vertical
    glUniformMatrix4fv(locModelLoc, 1, GL_FALSE, glm::value_ptr(Mv));
    glDrawArrays(GL_TRIANGLES, 0, VERTS_CUBO);

    glBindVertexArray(0);
    glUniform1i(locEsEmisivo, 0);  // restaurar iluminacion normal
    glEnable(GL_DEPTH_TEST);
}

// =============================================================================
//  inicializarIluminacion()
//  Sube al shader todos los datos de iluminacion del frame.
// =============================================================================
void inicializarIluminacion()
{
    unsigned int vL = glGetUniformLocation(shaderPrograma, "Mview");
    unsigned int pL = glGetUniformLocation(shaderPrograma, "Mproj");
    aplicarCamara(vL, pL);  // subir matrices de camara

    glUniform3fv(locViewPos, 1, glm::value_ptr(posicionCamara));  // para el especular

    glm::vec3 luzDir = glm::normalize(glm::vec3(-0.4f, -1.0f, -0.3f));  // diagonal desde arriba-derecha
    glUniform3fv(locLuzDir, 1, glm::value_ptr(luzDir));

    glUniform1f(locAmbiente, esDeDia ? 0.40f : 0.03f);  // de noche casi sin luz ambiente

    actualizarLucesPuntuales();  // subir posicion y color de todos los focos
}

// =============================================================================
//  dibujar()
//  Funcion principal: se llama una vez por frame.
// =============================================================================
void dibujar(int w, int h)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // limpiar color y profundidad
    recalcularAO();  // solo recalcula si el mundo cambio (mundoCambiadoAO==true)

    // Dibujar el cielo primero (sin depth write, siempre al fondo)
    unsigned int vS = glGetUniformLocation(shaderSky, "Mview");
    unsigned int pS = glGetUniformLocation(shaderSky, "Mproj");
    dibujarSky(vS, pS);

    glUseProgram(shaderPrograma);  // activar el shader principal para el resto
    inicializarIluminacion(); // subir luz, camara y luces puntuales al shader
    dibujarMundo(); // opacos, cayendo, cristal
    dibujarCursor(); // wireframe de la celda apuntada
    dibujarHUD(); // barra de seleccion y cruz
}

// se llama cuando la ventana cambia de tamano
void framebuffer_size_callback(GLFWwindow*, int w, int h) { glViewport(0, 0, w, h); }

// =============================================================================
//  MAIN
// =============================================================================
int main()
{
    // Inicializar GLFW (sistema de ventanas)
    if (!glfwInit()) { 
        printf("Error GLFW\n"); 
        return -1; 
    }

    // Pedir OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear la ventana
    GLFWwindow* ventana = glfwCreateWindow(ANCHO_VENTANA, ALTO_VENTANA, "Ciudad Voxel", nullptr, nullptr);
    if (!ventana) { printf("Error ventana\n"); glfwTerminate(); return -1; }
    glfwMakeContextCurrent(ventana); // asociar el contexto OpenGL a esta ventana
    glfwSwapInterval(1);  // esperar al refresco del monitor (evita tearing)
    glfwSetFramebufferSizeCallback(ventana, framebuffer_size_callback);

    // Inicializar GLAD: carga las funciones de OpenGL del driver de la GPU
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { 
        printf("Error GLAD\n"); 
        return -1; 
    }

    glEnable(GL_DEPTH_TEST); // activar el test de profundidad (objetos tapan a los de detras)
    glDisable(GL_CULL_FACE); // no descartar caras traseras (queremos verlas desde dentro)
    glEnable(GL_BLEND);  // activar mezcla de colores (necesario para el cristal transparente)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // formula estandar de transparencia
    glClearColor(0.04f, 0.05f, 0.10f, 1.0f);  // color de fondo (azul muy oscuro)

    // Compilar y enlazar los shaders desde archivo
    shaderPrograma = setShaders("shader_ciudad.vert", "shader_ciudad.frag");
    if (!shaderPrograma) { 
        printf("Error shader principal\n"); 
        return -1; 
    }
    shaderSky = setShaders("shader_sky.vert", "shader_sky.frag");
    if (!shaderSky) { 
        printf("Error shader sky\n"); 
        return -1; 
    }

    // Obtener los identificadores (locations) de los uniforms una sola vez
    glUseProgram(shaderPrograma);
    locModelLoc = glGetUniformLocation(shaderPrograma, "Mmodel");
    locUsarTextura = glGetUniformLocation(shaderPrograma, "usarTextura");
    locTextura = glGetUniformLocation(shaderPrograma, "textura");
    locColorObj = glGetUniformLocation(shaderPrograma, "colorObj");
    locLuzDir = glGetUniformLocation(shaderPrograma, "luzDir");
    locAmbiente = glGetUniformLocation(shaderPrograma, "ambiente");
    locViewPos = glGetUniformLocation(shaderPrograma, "viewPos");
    locEsEmisivo = glGetUniformLocation(shaderPrograma, "esEmisivo");
    locColorEmisivo = glGetUniformLocation(shaderPrograma, "colorEmisivo");

    // Locations del array de luces puntuales (una por cada slot)
    char buf[64];
    for (int i = 0; i < MAX_LUCES; i++) {
        sprintf(buf, "lucesPuntuales[%d].posicion", i); locLuzPos[i] = glGetUniformLocation(shaderPrograma, buf);
        sprintf(buf, "lucesPuntuales[%d].color", i); locLuzColor[i] = glGetUniformLocation(shaderPrograma, buf);
        sprintf(buf, "lucesPuntuales[%d].radio", i); locLuzRadio[i] = glGetUniformLocation(shaderPrograma, buf);
        sprintf(buf, "lucesPuntuales[%d].activa", i); locLuzActiva[i] = glGetUniformLocation(shaderPrograma, buf);
    }

    crearGeometria(); // subir geometria del cubo y la esfera a la GPU
    cargarTodasLasTexturas();  // subir imagenes a la GPU
    generarMundoInicial();  // construir la ciudad en el mundo 
    tiempoAnterior = glfwGetTime();

    printf("\n============================================\n");
    printf("   CIUDAD VOXEL  -  Nuria & Iago\n");
    printf("============================================\n\n");
    printf("--- CAMARA ---\n");
    printf("  C             : alternar ORBITAL / PRIMERA PERSONA\n\n");
    printf("  [ORBITAL]\n");
    printf("  Flechas / A D : girar alrededor de la ciudad\n");
    printf("  W / S         : acercar / alejar zoom\n\n");
    printf("  [PRIMERA PERSONA]\n");
    printf("  Flechas       : girar la vista\n");
    printf("  W / S         : avanzar / retroceder\n");
    printf("  A / D         : desplazamiento lateral\n");
    printf("  Q / E         : bajar / subir altura\n\n");
    printf("--- BLOQUES ---\n");
    printf("  1:Asfalto  2:Fachada  3:Acera2  4:Acera3\n");
    printf("  5:Luz Blanca  6:Luz Naranja\n");
    printf("  7:Acera  8:Metal  9:Cristal\n\n");
    printf("  Z : colocar bloque apuntado\n");
    printf("  X : quitar bloque apuntado\n");
    printf("  Los bloques sin apoyo al suelo caen y desaparecen\n\n");
    printf("--- ILUMINACION ---\n");
    printf("  F : alternar DIA / NOCHE\n");
    printf("      Las farolas se encienden automaticamente de noche\n\n");
    printf("  ESC : salir\n");
    printf("============================================\n\n");

    // Bucle principal: se repite hasta que el usuario cierra la ventana
    while (!glfwWindowShouldClose(ventana)) {
        processInput(ventana);  // leer teclado y actualizar camara/mundo
        tiempo();  // calcular delta time y FPS
        actualizarGravedad();
        int w, h;
        glfwGetFramebufferSize(ventana, &w, &h);  // tamano actual de la ventana (puede haber cambiado)
        dibujar(w, h);  // dibujar el frame completo
        glfwSwapBuffers(ventana);  // mostrar el frame (intercambiar front y back buffer)
        glfwPollEvents(); // procesar eventos del sistema operativo (teclado, redimensionar...)
    }

    // Liberar recursos de GPU al salir
    glDeleteVertexArrays(1, &VAOcubo); 
    glDeleteBuffers(1, &VBOcubo); 
    glDeleteBuffers(1, &VBO_ao);
    glDeleteVertexArrays(1, &VAOsky);  
    glDeleteBuffers(1, &VBOsky);
    for (int i = 0; i < NUM_TIPOS; i++) {
        if (texturaPorTipo[i]) {
            glDeleteTextures(1, &texturaPorTipo[i]);
        }
    }
    if (texCieloDia) {
        glDeleteTextures(1, &texCieloDia);
    }
    if (texCieloNoche) {
        glDeleteTextures(1, &texCieloNoche);
    }
    glDeleteProgram(shaderPrograma);
    glDeleteProgram(shaderSky);
    glfwDestroyWindow(ventana);
    glfwTerminate();
    return 0;
}