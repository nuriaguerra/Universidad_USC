// =============================================================================
//  Ciudad.cpp  -  Ciudad de cubos/voxels
//  Nuria Guerra Casal  y  Iago Leis Fernandez
// =============================================================================
//
//  Tecnicas implementadas:
//    - Geometria con VAO/VBO: cubo unitario compartido (igual que el SS)
//    - Iluminacion Phong: ambiente + difusa (Lambert) + especular (Blinn-Phong)
//    - Hasta MAX_LUCES fuentes de luz puntual simultaneas
//    - Ambient Occlusion por vertice (CPU -> VBO dinamico)
//    - Texturizado con mipmaps
//    - Skysphere con proyeccion esferica (UV calculadas en el fragment shader)
//    - Dos camaras: orbital (coordenadas esfericas) y primera persona
//    - Dia/noche alternado con tecla F
//    - Farolas decorativas: geometria no-voxel escalada con glm::scale
//    - TIPO_TIERRA: bloque cristal semitransparente (alpha 0.35)
//    - Gravedad: bloques sin conexion al suelo caen y desaparecen
//      (BFS flood-fill desde y==0 + cinematica v=v0+g*dt, y=y0+v*dt)
//
//  Mejora de rendimiento al colocar/quitar:
//    El array lineal original causaba hayBloque() O(n) -> recalcularAO() O(n^2).
//    Sustituido por unordered_map<ivec3> -> hayBloque() O(1) -> AO O(n).
//
//  Formulas de referencia:
//    Coordenadas esfericas: x=r*cos(phi)*cos(th), y=r*sin(phi), z=r*cos(phi)*sin(th)
//    Proyeccion esferica UV: u=atan(z,x)/(2PI)+0.5, v=asin(y)/PI+0.5
//    Camara FPS: frente.x=cos(yaw)*cos(pitch), .y=sin(pitch), .z=sin(yaw)*cos(pitch)
//    Caida libre: v=v0+g*dt, y=y0+v*dt  (g=-9.8 u/s^2)
//
//  CONTROLES:
//    C            -> cambiar camara (ORBITAL / PRIMERA PERSONA)
//    Flechas / AD -> ORBITAL: girar  |  FPS: girar vista
//    W / S        -> ORBITAL: zoom   |  FPS: avanzar/retroceder
//    A / D (FPS)  -> desplazamiento lateral
//    Q / E (FPS)  -> bajar / subir altura
//    1 - 9        -> seleccionar tipo de bloque
//    Z            -> colocar bloque apuntado
//    X            -> quitar bloque apuntado
//    F            -> alternar dia / noche
//    ESC          -> salir
// =============================================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <BibliotecasCurso/lecturaShader_0_9.h>

#define STB_IMAGE_IMPLEMENTATION          // define la implementacion de stb_image en este translation unit
#include <BibliotecasCurso/stb_image.h>

#include <iostream>
#include <vector>
#include <unordered_map>   // necesario para busqueda O(1) en el mundo voxel
#include <cmath>
#include <string>

// =============================================================================
//  CONSTANTES GLOBALES
// =============================================================================

static const int   ANCHO_VENTANA = 1280;
static const int   ALTO_VENTANA  = 720;
static const float PI            = 3.14159265358979f;
static const int   VERTS_CUBO   = 36;    // 6 caras * 2 triangulos * 3 vertices
static const int   MAX_LUCES    = 36;    // numero maximo de luces puntuales simultaneas

// =============================================================================
//  TIPOS DE BLOQUE
//  Cada constante es un indice en texturaPorTipo[] y en NOMBRES_TIPO[].
//  Los tipos con indice >= TIPO_LUZ_BASE son emisivos: devuelven colorEmisivo
//  directamente sin calculo de luz (igual que el Sol en el Sistema Solar).
//  TIPO_TIERRA se dibuja semitransparente (cristal) con alpha 0.35.
// =============================================================================

static const int TIPO_ASFALTO    = 0;
static const int TIPO_FACHADA    = 1;
static const int TIPO_TECHO      = 2;
static const int TIPO_PIEDRA     = 3;
static const int TIPO_LUZ_BASE   = 4;    // primer tipo emisivo; los >= este valor emiten luz
static const int TIPO_LUZ_BLANCA = 4;
static const int TIPO_LUZ_NAR    = 5;
static const int TIPO_ACERA      = 6;
static const int TIPO_METAL      = 7;
static const int TIPO_TIERRA     = 8;    // cristal: se dibuja con alpha < 1
static const int NUM_TIPOS       = 9;

static const char* NOMBRES_TIPO[NUM_TIPOS] = {
    "Asfalto", "Fachada", "Techo", "Piedra",
    "Luz Blanca", "Luz Naranja", "Acera", "Metal", "Cristal"
};

// Colores RGB de los dos tipos emisivos (indice 0=blanca, 1=naranja)
static const glm::vec3 COLOR_LUZ[2] = {
    {1.0f, 1.0f, 0.95f},   // blanca calida
    {1.0f, 0.55f, 0.1f},   // naranja neon
};

// Radio de atenuacion de cada luz puntual en unidades de mundo
static const float RADIO_LUZ[2] = { 15.0f, 5.0f };

// =============================================================================
//  objetoEscena
//  Almacena los datos de transformacion y render de un objeto singular.
//  Equivalente a objetoCeleste del Sistema Solar.
//  Se usa para la skysphere (unico objeto no-voxel con VAO propio).
// =============================================================================

typedef struct {
    float px, py, pz;    // posicion en world space
    float angulo_rot;    // rotacion acumulada sobre el eje Y (grados)
    float velocidad;     // velocidad de rotacion (grados/segundo)
    float sx, sy, sz;    // escala en cada eje
    unsigned int VAO;    // identificador del VAO en GPU
    int   num_vert;      // numero de vertices para glDrawArrays
} objetoEscena;

objetoEscena skySphere = { 0,0,0, 0,0, 300,300,300, 0, 0 }; // esfera de radio 300 centrada en origen

// =============================================================================
//  MUNDO VOXEL
//
//  Sustituimos el array mundo[] por dos estructuras complementarias:
//
//  mundoMap: unordered_map con clave ivec3 -> hayBloque() pasa de O(n) a O(1).
//            Esto convierte recalcularAO() de O(n^2) a O(n).
//
//  mundoArray: vector de EntradaMundo para iterar en orden en dibujarMundo()
//              y recalcularAO() sin pagar el coste de iteracion del mapa.
//
//  Invariante: ambas estructuras tienen exactamente las mismas entradas.
//  colocarBloque/quitarBloque mantienen este invariante.
// =============================================================================

// Funcion hash para usar glm::ivec3 como clave de unordered_map
struct IVec3Hash {
    size_t operator()(const glm::ivec3& v) const {
        size_t h = std::hash<int>()(v.x);
        h ^= std::hash<int>()(v.y) + 0x9e3779b9 + (h << 6) + (h >> 2); // mezcla el bit de y
        h ^= std::hash<int>()(v.z) + 0x9e3779b9 + (h << 6) + (h >> 2); // mezcla el bit de z
        return h;
    }
};

// Estructura de una entrada en mundoArray (equivalente a bloqueVoxel del SS)
struct EntradaMundo {
    glm::ivec3 pos;   // posicion entera en la cuadricula
    int        tipo;  // tipo de material
};

std::unordered_map<glm::ivec3, int, IVec3Hash> mundoMap;   // busqueda O(1) por posicion
std::vector<EntradaMundo>                       mundoArray; // iteracion eficiente para render/AO

bool mundoCambiadoAO = true;       // true -> recalcularAO() debe ejecutarse
int  tipoSeleccionado = TIPO_FACHADA; // bloque activo para la accion de colocar

// =============================================================================
//  FISICA: BLOQUES EN CAIDA LIBRE
//
//  Un bloque cae si no esta conectado al suelo (y==0) mediante ninguna cadena
//  de vecinos adyacentes en las 6 direcciones.
//  La deteccion usa BFS flood-fill desde todos los bloques en y==0.
//  La cinematica es identica a la del Sistema Solar:
//    velocidadY += g * dt
//    posY       += velocidadY * dt
//  El bloque desaparece al llegar a posY <= 0.
// =============================================================================

struct BloqueCayendo {
    glm::ivec3 posOriginal; // posicion de origen (ya borrada del mundo estatico)
    int        tipo;        // tipo de material para dibujarlo mientras cae
    float      posY;        // posicion Y continua actual
    float      velocidadY;  // velocidad vertical (negativa = cae)
};

std::vector<BloqueCayendo> bloquesCayendo; // lista de bloques actualmente en caida

// Las 6 direcciones cardinales para el BFS
static const glm::ivec3 DIRS6[6] = {
    {1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}
};

// =============================================================================
//  TIEMPO (identico al Sistema Solar)
// =============================================================================

double tiempoActual   = 0.0;    // segundos desde que arranco GLFW
double tiempoAnterior = 0.0;
double lapsoTime      = 0.0;    // delta time del frame actual
int    contadorFPS    = 0;

// =============================================================================
//  DIA / NOCHE
//  esDeDia controla la intensidad ambiental y la textura del cielo.
//  Se alterna con la tecla F (con debounce).
// =============================================================================

bool esDeDia = true;

bool teclaFPresionada = false;
bool teclaCPresionada = false;
bool teclaZPresionada = false;
bool teclaXPresionada = false;

// =============================================================================
//  CAMARAS
//  modoCamara 0 = ORBITAL (coordenadas esfericas, orbita alrededor del origen)
//  modoCamara 1 = PRIMERA PERSONA (libre, con yaw/pitch)
// =============================================================================

int modoCamara = 0;

float alpha      = 0.3f;    // angulo horizontal de la camara orbital (radianes)
float beta       = 0.4f;    // angulo vertical de la camara orbital (radianes)
float distCamara = 40.0f;   // distancia al punto objetivo en modo orbital

glm::vec3 posicionFPS = {5.0f, 3.0f, 15.0f}; // posicion inicial de la camara FPS
float     yawFPS      = -90.0f;               // giro horizontal (grados)
float     pitchFPS    = -10.0f;               // inclinacion vertical (grados)
glm::vec3 frenteFPS   = {0.0f, 0.0f, -1.0f}; // vector de vision actual de la FPS

glm::vec3 posicionCamara = glm::vec3(0.0f, 10.0f, 0.0f); // posicion actual de la camara (cualquier modo)

static const float VEL_ORBITAL = 1.0f;   // radianes/segundo para la camara orbital
static const float VEL_FPS     = 6.0f;   // unidades/segundo para el movimiento FPS
static const float VEL_GIRO    = 60.0f;  // grados/segundo para el giro FPS

// =============================================================================
//  SHADERS
// =============================================================================

GLuint shaderPrograma = 0;  // shader principal: Phong + textura + luces puntuales + AO
GLuint shaderSky      = 0;  // shader de la skysphere: proyeccion esferica, sin iluminacion

// =============================================================================
//  VAOs / VBOs
// =============================================================================

GLuint VAOcubo = 0, VBOcubo = 0;  // cubo unitario compartido por todos los bloques
GLuint VBO_ao  = 0;               // VBO del atributo AO (location 3, GL_DYNAMIC_DRAW)
GLuint VAOsky  = 0, VBOsky  = 0;
GLsizei numVertsSky = 0;           // numero de vertices de la skysphere

// =============================================================================
//  TEXTURAS
// =============================================================================

GLuint texturaPorTipo[NUM_TIPOS];  // una textura por tipo de bloque
GLuint texCieloDia   = 0;          // skysphere diurna
GLuint texCieloNoche = 0;          // skysphere nocturna

// =============================================================================
//  UNIFORMS del shader principal
//  Se guardan como variables globales para no llamar a glGetUniformLocation
//  en cada frame (es caro).
// =============================================================================

static GLint locUsarTextura  = -1;  // 1=usar textura, 0=usar colorObj plano
static GLint locTextura      = -1;  // sampler2D de la textura (unidad 0)
static GLint locColorObj     = -1;  // color plano cuando no hay textura
static GLint locEsEmisivo    = -1;  // 1=bloque emisivo (sin luz), 0=normal
static GLint locColorEmisivo = -1;  // color del bloque emisivo
static GLint locModelLoc     = -1;  // matriz Mmodel (object->world)
static GLint locLuzDir       = -1;  // direccion de la luz solar
static GLint locAmbiente     = -1;  // intensidad ambiental (dia/noche)
static GLint locViewPos      = -1;  // posicion de la camara (para especular)
static GLint locAlphaObj     = -1;  // alpha del fragmento (1.0=opaco, 0.35=cristal)
// Arrays de uniforms para las luces puntuales
static GLint locLuzPos[MAX_LUCES], locLuzColor[MAX_LUCES];
static GLint locLuzRadio[MAX_LUCES], locLuzActiva[MAX_LUCES];

// =============================================================================
//  AMBIENT OCCLUSION POR VERTICE
//
//  Para cada vertice de cada bloque se cuentan los vecinos voxel que rodean
//  esa esquina (maximo 3). Cada vecino reduce la luminosidad un 10%.
//    AO(v) = 1.0 - 0.10 * n_vecinos,  AO in [0.7, 1.0]
//
//  Ref: Al Saville, "Ambient Occlusion for Voxel Landscapes" (0fps.net)
//
//  AO_OFFSETS[v][k]: offset al k-esimo vecino del vertice v-esimo del cubo.
//  Los 36 vertices estan en el mismo orden que los floats de crearVAOcubo().
// =============================================================================

std::vector<float> bufferAO;  // un float por vertice de cada bloque del mundo

static const glm::ivec3 AO_OFFSETS[36][3] = {
    // cara Z-
    {{-1,-1,-1},{0,-1,-1},{-1,0,-1}}, {{1,-1,-1},{0,-1,-1},{1,0,-1}},
    {{1,1,-1},{0,1,-1},{1,0,-1}},     {{1,1,-1},{0,1,-1},{1,0,-1}},
    {{-1,1,-1},{0,1,-1},{-1,0,-1}},   {{-1,-1,-1},{0,-1,-1},{-1,0,-1}},
    // cara Z+
    {{-1,-1,1},{0,-1,1},{-1,0,1}},    {{1,-1,1},{0,-1,1},{1,0,1}},
    {{1,1,1},{0,1,1},{1,0,1}},        {{1,1,1},{0,1,1},{1,0,1}},
    {{-1,1,1},{0,1,1},{-1,0,1}},      {{-1,-1,1},{0,-1,1},{-1,0,1}},
    // cara X-
    {{-1,1,1},{-1,0,1},{-1,1,0}},     {{-1,1,-1},{-1,0,-1},{-1,1,0}},
    {{-1,-1,-1},{-1,0,-1},{-1,-1,0}}, {{-1,-1,-1},{-1,0,-1},{-1,-1,0}},
    {{-1,-1,1},{-1,0,1},{-1,-1,0}},   {{-1,1,1},{-1,0,1},{-1,1,0}},
    // cara X+
    {{1,1,1},{1,0,1},{1,1,0}},        {{1,1,-1},{1,0,-1},{1,1,0}},
    {{1,-1,-1},{1,0,-1},{1,-1,0}},    {{1,-1,-1},{1,0,-1},{1,-1,0}},
    {{1,-1,1},{1,0,1},{1,-1,0}},      {{1,1,1},{1,0,1},{1,1,0}},
    // cara Y-
    {{-1,-1,-1},{0,-1,-1},{-1,-1,0}}, {{1,-1,-1},{0,-1,-1},{1,-1,0}},
    {{1,-1,1},{0,-1,1},{1,-1,0}},     {{1,-1,1},{0,-1,1},{1,-1,0}},
    {{-1,-1,1},{0,-1,1},{-1,-1,0}},   {{-1,-1,-1},{0,-1,-1},{-1,-1,0}},
    // cara Y+
    {{-1,1,-1},{0,1,-1},{-1,1,0}},    {{1,1,-1},{0,1,-1},{1,1,0}},
    {{1,1,1},{0,1,1},{1,1,0}},        {{1,1,1},{0,1,1},{1,1,0}},
    {{-1,1,1},{0,1,1},{-1,1,0}},      {{-1,1,-1},{0,1,-1},{-1,1,0}},
};

// =============================================================================
//  crearVAOcubo()
//  Cubo unitario centrado en el origen, compartido por todos los bloques.
//  Stride: 8 floats/vertice -> pos(3) + normal(3) + uv(2)
//  Locations: 0=pos, 1=normal, 2=uv, 3=AO (VBO separado, GL_DYNAMIC_DRAW)
// =============================================================================
static void crearVAOcubo()
{
    // Vertices del cubo: pos(3) + normal(3) + uv(2) = 8 floats por vertice
    float v[] = {
        -0.5f,-0.5f,-0.5f, 0,0,-1, 0,0,  0.5f,-0.5f,-0.5f, 0,0,-1, 1,0,
         0.5f, 0.5f,-0.5f, 0,0,-1, 1,1,  0.5f, 0.5f,-0.5f, 0,0,-1, 1,1,
        -0.5f, 0.5f,-0.5f, 0,0,-1, 0,1, -0.5f,-0.5f,-0.5f, 0,0,-1, 0,0,
        -0.5f,-0.5f, 0.5f, 0,0,1, 0,0,   0.5f,-0.5f, 0.5f, 0,0,1, 1,0,
         0.5f, 0.5f, 0.5f, 0,0,1, 1,1,   0.5f, 0.5f, 0.5f, 0,0,1, 1,1,
        -0.5f, 0.5f, 0.5f, 0,0,1, 0,1,  -0.5f,-0.5f, 0.5f, 0,0,1, 0,0,
        -0.5f, 0.5f, 0.5f,-1,0,0, 1,1,  -0.5f, 0.5f,-0.5f,-1,0,0, 0,1,
        -0.5f,-0.5f,-0.5f,-1,0,0, 0,0,  -0.5f,-0.5f,-0.5f,-1,0,0, 0,0,
        -0.5f,-0.5f, 0.5f,-1,0,0, 1,0,  -0.5f, 0.5f, 0.5f,-1,0,0, 1,1,
         0.5f, 0.5f, 0.5f, 1,0,0, 1,1,   0.5f, 0.5f,-0.5f, 1,0,0, 0,1,
         0.5f,-0.5f,-0.5f, 1,0,0, 0,0,   0.5f,-0.5f,-0.5f, 1,0,0, 0,0,
         0.5f,-0.5f, 0.5f, 1,0,0, 1,0,   0.5f, 0.5f, 0.5f, 1,0,0, 1,1,
        -0.5f,-0.5f,-0.5f, 0,-1,0, 0,1,  0.5f,-0.5f,-0.5f, 0,-1,0, 1,1,
         0.5f,-0.5f, 0.5f, 0,-1,0, 1,0,  0.5f,-0.5f, 0.5f, 0,-1,0, 1,0,
        -0.5f,-0.5f, 0.5f, 0,-1,0, 0,0, -0.5f,-0.5f,-0.5f, 0,-1,0, 0,1,
        -0.5f, 0.5f,-0.5f, 0,1,0, 0,1,   0.5f, 0.5f,-0.5f, 0,1,0, 1,1,
         0.5f, 0.5f, 0.5f, 0,1,0, 1,0,   0.5f, 0.5f, 0.5f, 0,1,0, 1,0,
        -0.5f, 0.5f, 0.5f, 0,1,0, 0,0,  -0.5f, 0.5f,-0.5f, 0,1,0, 0,1,
    };

    glGenVertexArrays(1,&VAOcubo);   // crear el VAO que agrupa todos los atributos
    glGenBuffers(1,&VBOcubo);        // VBO para los vertices estaticos del cubo
    glBindVertexArray(VAOcubo);
    glBindBuffer(GL_ARRAY_BUFFER, VBOcubo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW); // subir vertices a GPU (estatico)

    // location 0: posicion (3 floats, stride 8*sizeof(float), offset 0)
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    // location 1: normal (3 floats, offset despues de los 3 de posicion)
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    // location 2: coordenada UV (2 floats, offset despues de posicion y normal)
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);

    // location 3: AO por vertice en VBO separado
    glGenBuffers(1,&VBO_ao);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_ao);
    // GL_DYNAMIC_DRAW: se actualiza frecuentemente (cada vez que cambia el mundo)
    glBufferData(GL_ARRAY_BUFFER, 5000*VERTS_CUBO*sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(3,1,GL_FLOAT,GL_FALSE,sizeof(float),(void*)0); // un float por vertice
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER,0);
    glBindVertexArray(0);
}

// =============================================================================
//  crearVAOsky()
//  Esfera de radio 300, generada por subdivision de meridianos y paralelos.
//  Solo se almacena la posicion (location 0); las UV se calculan en el fragment.
//
//  Formula (coordenadas esfericas -> cartesianas):
//    x = r*cos(phi)*cos(theta)
//    y = r*sin(phi)
//    z = r*cos(phi)*sin(theta)
// =============================================================================
static void crearVAOsky(int stacks=32, int slices=32, float radio=300.0f)
{
    std::vector<float> verts;
    float pasoLat=PI/stacks;        // paso en latitud entre paralelos
    float pasoLon=2.0f*PI/slices;   // paso en longitud entre meridianos

    for (int i=0;i<stacks;i++) {
        float phi0=-PI/2.0f+i*pasoLat;   // angulo de latitud inferior del quad
        float phi1=phi0+pasoLat;           // angulo de latitud superior del quad
        for (int j=0;j<slices;j++) {
            float t0=j*pasoLon, t1=t0+pasoLon;  // longitudes izq/der del quad
            // Convierte angulos esfericos a posicion cartesiana
            auto esf=[&](float ph,float th)->glm::vec3{
                return{cosf(ph)*cosf(th)*radio,sinf(ph)*radio,cosf(ph)*sinf(th)*radio};
            };
            glm::vec3 a=esf(phi0,t0),b=esf(phi1,t0),c=esf(phi1,t1),d=esf(phi0,t1);
            // Dos triangulos por quad
            verts.insert(verts.end(),{a.x,a.y,a.z,b.x,b.y,b.z,c.x,c.y,c.z});
            verts.insert(verts.end(),{a.x,a.y,a.z,c.x,c.y,c.z,d.x,d.y,d.z});
        }
    }

    numVertsSky=(GLsizei)(verts.size()/3);  // total de vertices (cada uno con 3 floats)
    glGenVertexArrays(1,&VAOsky); glGenBuffers(1,&VBOsky);
    glBindVertexArray(VAOsky);
    glBindBuffer(GL_ARRAY_BUFFER,VBOsky);
    glBufferData(GL_ARRAY_BUFFER,verts.size()*sizeof(float),verts.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0); // solo posicion
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    skySphere.VAO=VAOsky;             // asignar el VAO al objeto skysphere (patron del SS)
    skySphere.num_vert=numVertsSky;
}

// Crea todos los VAOs/VBOs de la escena (equivalente a crearGeometria del SS)
void crearGeometria() { crearVAOcubo(); crearVAOsky(); }

// =============================================================================
//  cargarTextura()
//  Identica al Sistema Solar: carga imagen del disco y la sube como textura 2D.
//  Si el fichero no existe crea una textura magenta 2x2 como aviso visual.
// =============================================================================
unsigned int cargarTextura(const char* ruta)
{
    unsigned int id;
    glGenTextures(1,&id);             // generar identificador de textura en GPU
    glBindTexture(GL_TEXTURE_2D,id);

    // Repetir la textura cuando las UV salen de [0,1]
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    // Filtrado con mipmaps (evita aliasing en la distancia)
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);

    int ancho,alto,ch;
    stbi_set_flip_vertically_on_load(1);  // OpenGL tiene el eje Y invertido respecto a las imagenes
    unsigned char* datos=stbi_load(ruta,&ancho,&alto,&ch,0);  // cargar imagen del disco

    if (datos) {
        GLenum fmt=(ch==4)?GL_RGBA:GL_RGB;  // elegir formato segun el numero de canales
        glTexImage2D(GL_TEXTURE_2D,0,fmt,ancho,alto,0,fmt,GL_UNSIGNED_BYTE,datos); // subir a GPU
        glGenerateMipmap(GL_TEXTURE_2D);    // generar todos los niveles de mipmap
        printf("Textura cargada: %s (%dx%d, %dch)\n",ruta,ancho,alto,ch);
    } else {
        // Textura magenta 2x2 para que el error sea visible sin que crashee
        unsigned char mag[]={255,0,255,255,0,0,0,255,0,0,0,255,255,0,255,255};
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,2,2,0,GL_RGBA,GL_UNSIGNED_BYTE,mag);
        printf("AVISO: textura no encontrada: %s\n",ruta);
    }

    stbi_image_free(datos);          // liberar la imagen de RAM (ya esta en GPU)
    glBindTexture(GL_TEXTURE_2D,0);
    return id;
}

// =============================================================================
//  cargarTodasLasTexturas()
//  TIPO_TIERRA = tex_cristal.png (PNG semitransparente, simula cristal)
// =============================================================================
void cargarTodasLasTexturas()
{
    texturaPorTipo[TIPO_ASFALTO]    = cargarTextura("tex_asfalto.jpg");
    texturaPorTipo[TIPO_FACHADA]    = cargarTextura("tex_fachada.jpg");
    texturaPorTipo[TIPO_TECHO]      = cargarTextura("tex_techo.png");
    texturaPorTipo[TIPO_PIEDRA]     = cargarTextura("tex_piedra.png");
    texturaPorTipo[TIPO_ACERA]      = cargarTextura("tex_acera.jpg");
    texturaPorTipo[TIPO_METAL]      = cargarTextura("tex_metal.jpeg");
    texturaPorTipo[TIPO_TIERRA]     = cargarTextura("tex_cristal.png"); // cristal semitransparente
    texturaPorTipo[TIPO_LUZ_BLANCA] = 0;  // emisivos no necesitan textura
    texturaPorTipo[TIPO_LUZ_NAR]    = 0;
    texCieloDia   = cargarTextura("tex_cielo_dia.jpg");
    texCieloNoche = cargarTextura("tex_cielo_noche.jpg");
}

// =============================================================================
//  OPERACIONES SOBRE EL MUNDO VOXEL
//  hayBloque() es O(1) gracias al mapa; antes era O(n) con busqueda lineal.
// =============================================================================

// Devuelve true si existe un bloque activo en (x,y,z)
bool hayBloque(int x, int y, int z)
{
    return mundoMap.count(glm::ivec3(x,y,z)) > 0;  // count devuelve 0 o 1 en un map
}

// Agrega un bloque si la celda esta libre
void colocarBloque(int x, int y, int z, int tipo)
{
    glm::ivec3 pos(x,y,z);
    if (mundoMap.count(pos)) return;  // la celda ya esta ocupada, no duplicar
    mundoMap[pos] = tipo;             // insertar en el mapa para busqueda O(1)
    mundoArray.push_back({pos,tipo}); // insertar en el vector para iteracion eficiente
    mundoCambiadoAO = true;           // marcar para recalcular AO en el proximo frame
}

// Marca el bloque como eliminado (borra del mapa y del vector)
void quitarBloque(int x, int y, int z)
{
    glm::ivec3 pos(x,y,z);
    if (!mundoMap.count(pos)) return;  // el bloque no existe
    mundoMap.erase(pos);               // borrar del mapa
    // Swap-and-pop para eliminar del vector en O(1) sin reordenar
    for (int i=0;i<(int)mundoArray.size();i++) {
        if (mundoArray[i].pos==pos) {
            mundoArray[i]=mundoArray.back(); // poner el ultimo en la posicion i
            mundoArray.pop_back();           // eliminar el ultimo (ahora duplicado)
            break;
        }
    }
    mundoCambiadoAO = true;
}

// =============================================================================
//  recalcularAO()
//  Gracias a hayBloque() O(1), este recalculo es ahora O(n) en lugar de O(n^2).
//  Solo se ejecuta si mundoCambiadoAO==true (evaluacion diferida).
// =============================================================================
void recalcularAO()
{
    if (!mundoCambiadoAO) return;  // no hubo cambios, no recalcular
    mundoCambiadoAO = false;

    bufferAO.clear();
    bufferAO.reserve(mundoArray.size()*VERTS_CUBO);  // reservar espacio para evitar reallocaciones

    for (auto& e : mundoArray) {  // iterar sobre todos los bloques activos
        for (int v=0;v<VERTS_CUBO;v++) {  // para cada uno de los 36 vertices del cubo
            int n=0;  // contador de vecinos ocupados
            for (int k=0;k<3;k++)  // mirar los 3 vecinos de la esquina de este vertice
                if (hayBloque(e.pos.x+AO_OFFSETS[v][k].x,
                              e.pos.y+AO_OFFSETS[v][k].y,
                              e.pos.z+AO_OFFSETS[v][k].z)) n++;
            bufferAO.push_back(1.0f-0.10f*n);  // AO = 1.0 - 0.10*vecinos, in [0.7, 1.0]
        }
    }

    // Subir el buffer AO al VBO del atributo location 3
    glBindVertexArray(VAOcubo);
    glBindBuffer(GL_ARRAY_BUFFER,VBO_ao);
    glBufferSubData(GL_ARRAY_BUFFER,0,bufferAO.size()*sizeof(float),bufferAO.data()); // actualizar solo la parte usada
    glBindBuffer(GL_ARRAY_BUFFER,0);
    glBindVertexArray(0);
}

// =============================================================================
//  raycastMundo()
//  Lanza un rayo desde la camara con paso DT y devuelve el primer bloque.
//    cx,cy,cz: celda impactada (para quitar con X)
//    ax,ay,az: celda anterior  (para colocar con Z)
// =============================================================================
bool raycastMundo(int& cx,int& cy,int& cz,int& ax,int& ay,int& az)
{
    glm::vec3 origen,dir;
    if (modoCamara==0) {
        // En orbital el rayo va desde la camara hacia el origen de la escena
        origen=glm::vec3(distCamara*cosf(beta)*sinf(alpha),
                         distCamara*sinf(beta),
                         distCamara*cosf(beta)*cosf(alpha));
        dir=glm::normalize(-origen);  // hacia el origen
    } else {
        origen=posicionFPS;
        dir=glm::normalize(frenteFPS);  // hacia donde mira la camara FPS
    }

    const float DT=0.05f, MAX_D=25.0f;  // paso de avance y distancia maxima
    ax=(int)floorf(origen.x); ay=(int)floorf(origen.y); az=(int)floorf(origen.z);

    for (float t=DT;t<MAX_D;t+=DT) {
        glm::vec3 p=origen+dir*t;
        int bx=(int)floorf(p.x),by=(int)floorf(p.y),bz=(int)floorf(p.z);
        if (hayBloque(bx,by,bz)) { cx=bx;cy=by;cz=bz; return true; }  // impacto
        ax=bx; ay=by; az=bz;  // guardar la celda anterior al impacto
    }
    return false;  // sin impacto en la distancia maxima
}

// =============================================================================
//  FAROLAS DECORATIVAS
//  15 farolas distribuidas en el suelo 30x30.
//  No son bloques voxel: se dibujan con glm::scale directamente.
//  Cada una ocupa un slot en el array de luces puntuales del shader.
// =============================================================================
static const int NUM_FAROLAS = 15;
struct PosFarola { int x, z; };

PosFarola posicionFarolas[NUM_FAROLAS] = {
    // franja central horizontal (y==0)
    {-10,0},{-5,0},{0,0},{5,0},{10,0},
    // franja norte
    {-10,-8},{0,-8},{10,-8},
    // franja sur
    {-10, 8},{0, 8},{10, 8},
    // esquinas del suelo 30x30
    {-13,-13},{13,-13},{-13,13},{13,13}
};

// =============================================================================
//  generarMundoInicial()
//  Construye la ciudad proceduralmente. El mundo no se guarda en disco.
//  Suelo 30x30 (x,z en [-15,14]), 6 edificios y 15 farolas.
// =============================================================================
void generarMundoInicial()
{
    // Suelo 30x30: acera en el borde exterior (2 tiles), asfalto en el interior
    for (int x=-15;x<=14;x++)
        for (int z=-15;z<=14;z++) {
            bool esBorde=(x<=-14||x>=13||z<=-14||z>=13);  // borde exterior = acera
            colocarBloque(x,0,z,esBorde?TIPO_ACERA:TIPO_ASFALTO);
        }

    // Edificio 1: torre hueca 6x14x6 escalonada (noroeste)
    for (int y=1;y<=6;y++)
        for (int bx=-14;bx<=-9;bx++)
            for (int bz=-14;bz<=-9;bz++)
                if (bx==-14||bx==-9||bz==-14||bz==-9)
                    colocarBloque(bx,y,bz,TIPO_FACHADA);  // solo las paredes (hueco interior)
    for (int bx=-14;bx<=-9;bx++) for (int bz=-14;bz<=-9;bz++) colocarBloque(bx,7,bz,TIPO_FACHADA);  // techo base
    for (int y=8;y<=14;y++)
        for (int bx=-13;bx<=-10;bx++)
            for (int bz=-13;bz<=-10;bz++)
                if (bx==-13||bx==-10||bz==-13||bz==-10)
                    colocarBloque(bx,y,bz,TIPO_FACHADA);  // torre superior
    for (int bx=-13;bx<=-10;bx++) for (int bz=-13;bz<=-10;bz++) colocarBloque(bx,15,bz,TIPO_FACHADA); // techo torre
    for (int y=16;y<=18;y++) colocarBloque(-11,y,-11,TIPO_METAL);  // antena de metal
    colocarBloque(-11,19,-11,TIPO_LUZ_BLANCA);  // luz en la punta de la antena
    // Ventanas de cristal semitransparente en la fachada este
    for (int y=2;y<=5;y+=3) {
        colocarBloque(-9,y,-13,TIPO_TIERRA);
        colocarBloque(-9,y,-12,TIPO_TIERRA);
        colocarBloque(-9,y,-11,TIPO_TIERRA);
    }

    // Edificio 2: torre de aguja 3x20x3 (noreste)
    for (int y=1;y<=20;y++)
        for (int bx=10;bx<=12;bx++)
            for (int bz=-14;bz<=-12;bz++)
                colocarBloque(bx,y,bz,TIPO_FACHADA);  // torre solida
    // Neon en bandas horizontales cada 4 plantas
    for (int y=4;y<=16;y+=4) {
        colocarBloque(10,y,-11,TIPO_LUZ_NAR);
        colocarBloque(11,y,-11,TIPO_LUZ_NAR);
        colocarBloque(12,y,-11,TIPO_LUZ_NAR);
    }
    colocarBloque(11,21,-13,TIPO_METAL);  // remate metalico en la cima

    // Edificio 3: bloque ancho 7x6 con retranqueo (centro-este)
    for (int y=1;y<=6;y++)
        for (int bx=7;bx<=13;bx++)
            for (int bz=-5;bz<=0;bz++)
                if (bx==7||bx==13||bz==-5||bz==0) colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=7;bx<=13;bx++) for (int bz=-5;bz<=0;bz++) colocarBloque(bx,7,bz,TIPO_FACHADA);
    for (int y=8;y<=11;y++)
        for (int bx=8;bx<=12;bx++)
            for (int bz=-4;bz<=-1;bz++)
                if (bx==8||bx==12||bz==-4||bz==-1) colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=8;bx<=12;bx++) for (int bz=-4;bz<=-1;bz++) colocarBloque(bx,12,bz,TIPO_FACHADA);
    // Escaparate de cristal en planta baja (fachada sur z==0)
    for (int bx=8;bx<=12;bx++) { colocarBloque(bx,2,0,TIPO_TIERRA); colocarBloque(bx,3,0,TIPO_TIERRA); }
    // Luces en azotea del piso superior
    for (int bx=9;bx<=11;bx+=2) colocarBloque(bx,12,-2,TIPO_LUZ_BLANCA);
    // Metal decorativo en azotea inferior
    for (int bx=8;bx<=12;bx+=2) colocarBloque(bx,7,-4,TIPO_METAL);

    // Edificio 4: L invertida 6x9 (sur-centro)
    for (int y=1;y<=9;y++)
        for (int bx=-6;bx<=0;bx++)
            for (int bz=7;bz<=11;bz++)
                if (bx==-6||bx==0||bz==7||bz==11) colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=-6;bx<=0;bx++) for (int bz=7;bz<=11;bz++) colocarBloque(bx,10,bz,TIPO_FACHADA);
    // Extension lateral
    for (int y=1;y<=5;y++)
        for (int bx=-6;bx<=-4;bx++)
            for (int bz=12;bz<=13;bz++)
                colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=-6;bx<=-4;bx++) for (int bz=12;bz<=13;bz++) colocarBloque(bx,6,bz,TIPO_FACHADA);
    // Neon en fachada sur exterior
    for (int y=2;y<=8;y+=3) { colocarBloque(-5,y,12,TIPO_LUZ_NAR); colocarBloque(-4,y,12,TIPO_LUZ_NAR); }
    // Cristal en planta baja fachada este (x==0)
    for (int bz=8;bz<=10;bz++) { colocarBloque(0,2,bz,TIPO_TIERRA); colocarBloque(0,3,bz,TIPO_TIERRA); }

    // Edificio 5: torre con base ancha (suroeste)
    for (int y=1;y<=4;y++)
        for (int bx=-14;bx<=-10;bx++)
            for (int bz=8;bz<=12;bz++)
                if (bx==-14||bx==-10||bz==8||bz==12) colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=-14;bx<=-10;bx++) for (int bz=8;bz<=12;bz++) colocarBloque(bx,5,bz,TIPO_FACHADA);
    for (int y=6;y<=13;y++)
        for (int bx=-13;bx<=-11;bx++)
            for (int bz=9;bz<=11;bz++)
                if (bx==-13||bx==-11||bz==9||bz==11) colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=-13;bx<=-11;bx++) for (int bz=9;bz<=11;bz++) colocarBloque(bx,14,bz,TIPO_FACHADA);
    colocarBloque(-12,15,10,TIPO_LUZ_BLANCA);  // luz en la cima
    for (int bx=-13;bx<=-11;bx++) colocarBloque(bx,5,8,TIPO_METAL);  // metal en la base de la torre

    // Edificio 6: bloque comercial 8x3 con cristalera (centro-norte)
    for (int y=1;y<=4;y++)
        for (int bx=-3;bx<=4;bx++)
            for (int bz=-7;bz<=-3;bz++)
                if (bx==-3||bx==4||bz==-7||bz==-3) colocarBloque(bx,y,bz,TIPO_FACHADA);
    for (int bx=-3;bx<=4;bx++) for (int bz=-7;bz<=-3;bz++) colocarBloque(bx,5,bz,TIPO_FACHADA);
    // Gran cristalera en fachada sur (z==-3)
    for (int bx=-2;bx<=3;bx++) for (int y=1;y<=3;y++) colocarBloque(bx,y,-3,TIPO_TIERRA);
    // Luces en azotea
    colocarBloque(0,5,-5,TIPO_LUZ_BLANCA); colocarBloque(2,5,-5,TIPO_LUZ_BLANCA);

    mundoCambiadoAO = true;   // forzar recalculo de AO al arrancar
    printf("Mundo generado: %d bloques\n", (int)mundoArray.size());
}

// =============================================================================
//  tiempo()  -  Calcula lapsoTime y muestra FPS una vez por segundo.
// =============================================================================
void tiempo()
{
    tiempoActual   = glfwGetTime();
    lapsoTime      = tiempoActual-tiempoAnterior;  // diferencia entre frames = delta time
    tiempoAnterior = tiempoActual;
    contadorFPS++;

    static double acum=0; acum+=lapsoTime;
    if (acum>=1.0) {
        printf("FPS:%d | Cam:%s | [%d]%s | Bloques:%d | Cayendo:%d | %s\n",
            contadorFPS, modoCamara==0?"ORBITAL":"FPS",
            tipoSeleccionado+1, NOMBRES_TIPO[tipoSeleccionado],
            (int)mundoArray.size(), (int)bloquesCayendo.size(),
            esDeDia?"DIA":"NOCHE");
        contadorFPS=0; acum=0;
    }
}

// =============================================================================
//  CAMARAS (misma estructura que el Sistema Solar)
// =============================================================================

// Calcula la posicion de la camara orbital usando coordenadas esfericas
glm::vec3 obtenerPosCamaraOrbital()
{
    return glm::vec3(
        distCamara*cosf(beta)*sinf(alpha),  // x = r*cos(beta)*sin(alpha)
        distCamara*sinf(beta),               // y = r*sin(beta)
        distCamara*cosf(beta)*cosf(alpha)    // z = r*cos(beta)*cos(alpha)
    );
}

void setupCamaraOrbital(unsigned int vL, unsigned int pL)
{
    posicionCamara=obtenerPosCamaraOrbital();
    // Perspectiva con FOV 60 grados, planos near/far para ver la ciudad completa
    glm::mat4 proj=glm::perspective(glm::radians(60.0f),(float)ANCHO_VENTANA/ALTO_VENTANA,0.1f,600.0f);
    glm::mat4 view=glm::lookAt(posicionCamara,glm::vec3(0,2,0),glm::vec3(0,1,0)); // mirando al origen
    glUniformMatrix4fv(pL,1,GL_FALSE,glm::value_ptr(proj));
    glUniformMatrix4fv(vL,1,GL_FALSE,glm::value_ptr(view));
}

void setupCamaraFPS(unsigned int vL, unsigned int pL)
{
    // Recalcular frenteFPS a partir de yaw y pitch
    frenteFPS.x=cosf(glm::radians(yawFPS))*cosf(glm::radians(pitchFPS));
    frenteFPS.y=sinf(glm::radians(pitchFPS));
    frenteFPS.z=sinf(glm::radians(yawFPS))*cosf(glm::radians(pitchFPS));
    frenteFPS=glm::normalize(frenteFPS);
    posicionCamara=posicionFPS;
    // FOV 75 grados, near muy bajo para poder ver de cerca en la primera persona
    glm::mat4 proj=glm::perspective(glm::radians(75.0f),(float)ANCHO_VENTANA/ALTO_VENTANA,0.05f,600.0f);
    glm::mat4 view=glm::lookAt(posicionFPS,posicionFPS+frenteFPS,glm::vec3(0,1,0));
    glUniformMatrix4fv(pL,1,GL_FALSE,glm::value_ptr(proj));
    glUniformMatrix4fv(vL,1,GL_FALSE,glm::value_ptr(view));
}

// Despacha al modo de camara activo (se llama dos veces por frame: sky y principal)
void aplicarCamara(unsigned int vL, unsigned int pL)
{
    if (modoCamara==0) setupCamaraOrbital(vL,pL);
    else               setupCamaraFPS(vL,pL);
}

// =============================================================================
//  processInput()  -  Lectura de teclado cada frame.
// =============================================================================
void processInput(GLFWwindow* ventana)
{
    float dt=  (float)lapsoTime;
    float velO=VEL_ORBITAL*dt;   // velocidad orbital escalada por dt (frame-rate independent)
    float velG=VEL_GIRO*dt;      // velocidad de giro FPS escalada por dt
    float velM=VEL_FPS*dt;       // velocidad de movimiento FPS escalada por dt

    if (glfwGetKey(ventana,GLFW_KEY_ESCAPE)==GLFW_PRESS) glfwSetWindowShouldClose(ventana,true);

    // Controles de la camara ORBITAL
    if (modoCamara==0) {
        if (glfwGetKey(ventana,GLFW_KEY_LEFT) ==GLFW_PRESS) alpha-=velO;  // girar izquierda
        if (glfwGetKey(ventana,GLFW_KEY_RIGHT)==GLFW_PRESS) alpha+=velO;  // girar derecha
        if (glfwGetKey(ventana,GLFW_KEY_UP)  ==GLFW_PRESS) beta=fminf(beta+velO,PI*0.49f);  // subir angulo
        if (glfwGetKey(ventana,GLFW_KEY_DOWN)==GLFW_PRESS) beta=fmaxf(beta-velO,0.05f);      // bajar angulo
        if (glfwGetKey(ventana,GLFW_KEY_A)==GLFW_PRESS) alpha-=velO;  // A/D equivale a flechas en orbital
        if (glfwGetKey(ventana,GLFW_KEY_D)==GLFW_PRESS) alpha+=velO;
        if (glfwGetKey(ventana,GLFW_KEY_W)==GLFW_PRESS) distCamara=fmaxf(distCamara-velM*5,5.f);    // zoom in
        if (glfwGetKey(ventana,GLFW_KEY_S)==GLFW_PRESS) distCamara=fminf(distCamara+velM*5,120.f);  // zoom out
    }

    // Controles de la camara PRIMERA PERSONA
    if (modoCamara==1) {
        if (glfwGetKey(ventana,GLFW_KEY_LEFT) ==GLFW_PRESS) yawFPS-=velG;                            // girar izquierda
        if (glfwGetKey(ventana,GLFW_KEY_RIGHT)==GLFW_PRESS) yawFPS+=velG;                            // girar derecha
        if (glfwGetKey(ventana,GLFW_KEY_UP)  ==GLFW_PRESS) pitchFPS=fminf(pitchFPS+velG, 89.f);     // mirar arriba
        if (glfwGetKey(ventana,GLFW_KEY_DOWN)==GLFW_PRESS) pitchFPS=fmaxf(pitchFPS-velG,-89.f);     // mirar abajo
        // Recalcular frente antes de moverse para que la direccion sea coherente
        frenteFPS.x=cosf(glm::radians(yawFPS))*cosf(glm::radians(pitchFPS));
        frenteFPS.y=sinf(glm::radians(pitchFPS));
        frenteFPS.z=sinf(glm::radians(yawFPS))*cosf(glm::radians(pitchFPS));
        frenteFPS=glm::normalize(frenteFPS);
        glm::vec3 derecha=glm::normalize(glm::cross(frenteFPS,glm::vec3(0,1,0)));  // vector lateral
        if (glfwGetKey(ventana,GLFW_KEY_W)==GLFW_PRESS) posicionFPS+=velM*frenteFPS;  // avanzar
        if (glfwGetKey(ventana,GLFW_KEY_S)==GLFW_PRESS) posicionFPS-=velM*frenteFPS;  // retroceder
        if (glfwGetKey(ventana,GLFW_KEY_A)==GLFW_PRESS) posicionFPS-=velM*derecha;    // lateral izq
        if (glfwGetKey(ventana,GLFW_KEY_D)==GLFW_PRESS) posicionFPS+=velM*derecha;    // lateral der
        if (glfwGetKey(ventana,GLFW_KEY_Q)==GLFW_PRESS) posicionFPS.y-=velM;  // bajar
        if (glfwGetKey(ventana,GLFW_KEY_E)==GLFW_PRESS) posicionFPS.y+=velM;  // subir
    }

    // Cambio de camara con debounce: solo actua en la pulsacion inicial
    if (glfwGetKey(ventana,GLFW_KEY_C)==GLFW_PRESS&&!teclaCPresionada) {
        modoCamara=(modoCamara==0)?1:0;
        printf("Camara: %s\n",modoCamara==0?"ORBITAL":"PRIMERA PERSONA");
        teclaCPresionada=true;  // bloquear hasta que se suelte la tecla
    }
    if (glfwGetKey(ventana,GLFW_KEY_C)==GLFW_RELEASE) teclaCPresionada=false;

    // Seleccion de bloque: teclas 1-9 sin debounce (cambio continuo mientras se pulsa)
    for (int k=0;k<NUM_TIPOS;k++)
        if (glfwGetKey(ventana,GLFW_KEY_1+k)==GLFW_PRESS) tipoSeleccionado=k;

    // Colocar bloque (debounce: un bloque por pulsacion)
    if (glfwGetKey(ventana,GLFW_KEY_Z)==GLFW_PRESS&&!teclaZPresionada) {
        int cx,cy,cz,ax,ay,az;
        if (raycastMundo(cx,cy,cz,ax,ay,az)&&!hayBloque(ax,ay,az)&&ay>=0) {
            colocarBloque(ax,ay,az,tipoSeleccionado);  // colocar en la celda anterior al impacto
            printf("Colocado (%d,%d,%d): %s\n",ax,ay,az,NOMBRES_TIPO[tipoSeleccionado]);
        }
        teclaZPresionada=true;
    }
    if (glfwGetKey(ventana,GLFW_KEY_Z)==GLFW_RELEASE) teclaZPresionada=false;

    // Quitar bloque (debounce)
    if (glfwGetKey(ventana,GLFW_KEY_X)==GLFW_PRESS&&!teclaXPresionada) {
        int cx,cy,cz,ax,ay,az;
        if (raycastMundo(cx,cy,cz,ax,ay,az)) {
            quitarBloque(cx,cy,cz);  // quitar el bloque impactado
            printf("Quitado (%d,%d,%d)\n",cx,cy,cz);
        }
        teclaXPresionada=true;
    }
    if (glfwGetKey(ventana,GLFW_KEY_X)==GLFW_RELEASE) teclaXPresionada=false;

    // Alternar dia/noche (debounce)
    if (glfwGetKey(ventana,GLFW_KEY_F)==GLFW_PRESS&&!teclaFPresionada) {
        esDeDia=!esDeDia;  // cambiar el estado
        teclaFPresionada=true;
        printf("Luz: %s\n",esDeDia?"DIA":"NOCHE");
    }
    if (glfwGetKey(ventana,GLFW_KEY_F)==GLFW_RELEASE) teclaFPresionada=false;
}

// =============================================================================
//  HELPERS DE TEXTURA
// =============================================================================

// Activa una textura en la unidad 0 y activa el flag usarTextura en el shader
void activarTextura(unsigned int texID)
{
    glActiveTexture(GL_TEXTURE0);          // seleccionar la unidad de textura 0
    glBindTexture(GL_TEXTURE_2D,texID);    // enlazar la textura a esa unidad
    glUniform1i(locUsarTextura,1);         // decirle al shader que use la textura
    glUniform1i(locTextura,0);             // decirle al shader que la textura esta en la unidad 0
}

// Desactiva la textura actual y desactiva el flag usarTextura
void desactivarTextura()
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,0);        // desenlazar
    glUniform1i(locUsarTextura,0);         // usar colorObj en lugar de textura
}

// =============================================================================
//  actualizarLucesPuntuales()
//  Rellena el array lucesPuntuales[] del shader con hasta MAX_LUCES fuentes.
//  Prioridad: bloques emisivos del mundo -> farolas decorativas (solo de noche).
//
//  Para cambiar la intensidad de las farolas de noche:
//    Radio (area iluminada): glUniform1f(locLuzRadio[slot], 8.0f)  <- este numero
//    Brillo: glUniform3f(locLuzColor[slot], R, G, B)               <- estos valores
// =============================================================================
void actualizarLucesPuntuales()
{
    int slot=0;  // indice del slot de luz puntual en el shader

    // Primer grupo: bloques emisivos del mundo (TIPO_LUZ_BLANCA y TIPO_LUZ_NAR)
    for (auto& e : mundoArray) {
        if (slot>=MAX_LUCES) break;
        if (e.tipo<TIPO_LUZ_BASE||e.tipo>TIPO_LUZ_NAR) continue;  // solo emisivos
        int idx=e.tipo-TIPO_LUZ_BASE;  // 0=blanca, 1=naranja
        glUniform1i(locLuzActiva[slot],1);  // activar este slot
        glUniform3f(locLuzPos[slot], e.pos.x+.5f,e.pos.y+.5f,e.pos.z+.5f);  // centro del bloque
        glUniform3f(locLuzColor[slot],COLOR_LUZ[idx].x,COLOR_LUZ[idx].y,COLOR_LUZ[idx].z);
        glUniform1f(locLuzRadio[slot],RADIO_LUZ[idx]);  // radio de atenuacion
        slot++;
    }

    // Segundo grupo: farolas decorativas (solo activas de noche)
    for (int f=0;f<NUM_FAROLAS&&slot<MAX_LUCES;f++) {
        if (esDeDia) {
            glUniform1i(locLuzActiva[slot],0);  // apagar de dia
        } else {
            glUniform1i(locLuzActiva[slot],1);
            glUniform3f(locLuzPos[slot], posicionFarolas[f].x+.5f,4.5f,posicionFarolas[f].z+.5f); // altura de la luminaria
            glUniform3f(locLuzColor[slot], 0.85f,0.75f,0.50f);  // luz calida y tenue
            glUniform1f(locLuzRadio[slot], 8.0f);  // radio reducido para efecto mas realista
        }
        slot++;
    }

    // Apagar todos los slots restantes que no se han usado
    for (int i=slot;i<MAX_LUCES;i++) glUniform1i(locLuzActiva[i],0);
}

// =============================================================================
//  actualizarGravedad()
//  BFS flood-fill desde el suelo (y==0) para detectar bloques aislados.
//  Los bloques no conectados caen con cinematica:
//    velocidadY += g * dt
//    posY       += velocidadY * dt
//  Al llegar a posY <= 0 el bloque desaparece.
//  Solo se recalcula cuando mundoCambiadoAO es true (cuando el mundo cambia).
// =============================================================================
void actualizarGravedad()
{
    const float G = -9.8f;              // aceleracion de la gravedad (unidades/s^2)
    float dt = (float)lapsoTime;

    // Detectar bloques aislados (solo cuando el mundo cambio)
    if (mundoCambiadoAO) {
        // BFS flood-fill desde todos los bloques en y==0 (el suelo)
        std::unordered_map<glm::ivec3,bool,IVec3Hash> anclado;  // visitados por el BFS
        std::vector<glm::ivec3> cola;  // cola del BFS (se usa como vector para simplicidad)

        // Sembrar con todos los bloques del suelo
        for (auto& e : mundoArray)
            if (e.pos.y==0) { anclado[e.pos]=true; cola.push_back(e.pos); }

        // Expandir el BFS a los 6 vecinos cardinales que existan en el mundo
        for (int i=0;i<(int)cola.size();i++) {
            for (auto& d : DIRS6) {
                glm::ivec3 vecino=cola[i]+d;
                if (mundoMap.count(vecino)&&!anclado.count(vecino)) {
                    anclado[vecino]=true;  // marcar como anclado
                    cola.push_back(vecino);  // agregar a la cola para continuar la expansion
                }
            }
        }

        // Los bloques no visitados por el BFS estan aislados del suelo -> caen
        std::vector<glm::ivec3> aEliminar;
        for (auto& e : mundoArray)
            if (e.pos.y>0&&!anclado.count(e.pos))  // y>0 para que el suelo nunca caiga
                aEliminar.push_back(e.pos);

        // Lanzar los bloques aislados
        for (auto& pos : aEliminar) {
            int tipo=mundoMap[pos];
            bloquesCayendo.push_back({pos,tipo,(float)pos.y,0.0f});  // crear bloque en caida
            quitarBloque(pos.x,pos.y,pos.z);  // retirarlo del mundo estatico
        }
    }

    // Aplicar cinematica a cada bloque en caida
    for (int j=(int)bloquesCayendo.size()-1;j>=0;j--) {
        bloquesCayendo[j].velocidadY+=G*dt;           // v = v0 + g*dt
        bloquesCayendo[j].posY      +=bloquesCayendo[j].velocidadY*dt;  // y = y0 + v*dt
        if (bloquesCayendo[j].posY<=0.0f) {
            // El bloque ha tocado el suelo: eliminarlo con swap-and-pop (O(1))
            bloquesCayendo[j]=bloquesCayendo.back();
            bloquesCayendo.pop_back();
        }
    }
}

// =============================================================================
//  dibujarSky()
//  La skysphere se dibuja primera y sin depth write para que nunca tape la escena.
//  Se traslada al centro de la camara cada frame para que siempre rodee la escena.
// =============================================================================
void dibujarSky(unsigned int vL, unsigned int pL)
{
    glUseProgram(shaderSky);
    glDepthMask(GL_FALSE);  // no escribir en depth buffer: la sky no tapa nada

    // Centrar la skysphere en la posicion de la camara
    glm::vec3 posCam=(modoCamara==0)?obtenerPosCamaraOrbital():posicionFPS;
    glm::mat4 M=glm::translate(glm::mat4(1.0f),posCam);
    glUniformMatrix4fv(glGetUniformLocation(shaderSky,"Mmodel"),1,GL_FALSE,glm::value_ptr(M));
    aplicarCamara(vL,pL);  // enviar view y projection al shader del cielo

    // Elegir textura segun el estado dia/noche
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,esDeDia?texCieloDia:texCieloNoche);
    glUniform1i(glGetUniformLocation(shaderSky,"texturaCielo"),0);  // textura en unidad 0

    glBindVertexArray(VAOsky);
    glDrawArrays(GL_TRIANGLES,0,numVertsSky);
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);   // restaurar escritura en depth buffer
    glUseProgram(shaderPrograma);  // volver al shader principal
}

// =============================================================================
//  dibujarFarolas()
//  Farolas no-voxel dibujadas con escalado directo, igual que las senales
//  del proyecto de la Grua Movil.
//    Poste: cubo escalado (0.25 x 4.0 x 0.25) con textura de metal
//    Luminaria: cubo aplanado (0.6 x 0.3 x 0.6), emisiva de noche / gris de dia
// =============================================================================
void dibujarFarolas()
{
    glBindVertexArray(VAOcubo);

    for (int f=0;f<NUM_FAROLAS;f++) {
        float bx=posicionFarolas[f].x+0.5f;  // centro del bloque en X
        float bz=posicionFarolas[f].z+0.5f;  // centro del bloque en Z

        // Poste: cubo estirado en Y y estrecho en X/Z para simular un poste real
        glUniform1i(locEsEmisivo,0);           // el poste no emite luz
        activarTextura(texturaPorTipo[TIPO_METAL]);  // textura metalica
        glUniform3f(locColorObj,1,1,1);        // sin tinte de color
        glUniform1f(locAlphaObj,1.0f);         // completamente opaco
        glm::mat4 M=glm::translate(glm::mat4(1.0f),glm::vec3(bx,2.0f,bz));  // centrar a y=2
        M=glm::scale(M,glm::vec3(0.25f,4.0f,0.25f));  // escalar: fino y alto
        glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);

        // Luminaria: cambia segun dia/noche
        if (esDeDia) {
            glUniform1i(locEsEmisivo,0);
            glUniform3f(locColorObj,0.6f,0.6f,0.6f);  // gris apagado de dia
        } else {
            glUniform1i(locEsEmisivo,1);  // emisiva de noche (sin calculo de luz)
            glUniform3f(locColorEmisivo,COLOR_LUZ[0].x,COLOR_LUZ[0].y,COLOR_LUZ[0].z);  // blanco calido
        }
        M=glm::translate(glm::mat4(1.0f),glm::vec3(bx,4.2f,bz));  // encima del poste
        M=glm::scale(M,glm::vec3(0.6f,0.3f,0.6f));  // aplanada como una capsula de luz
        glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    }

    glUniform1i(locEsEmisivo,0);
    desactivarTextura();
    glBindVertexArray(0);
}

// =============================================================================
//  dibujarMundo()
//  Pasada 1: bloques opacos (todos excepto TIPO_TIERRA).
//  Pasada 2: bloques en caida libre (dibujados en su posicion continua).
//  Pasada 3: cristal (TIPO_TIERRA) con glDepthMask(GL_FALSE) y alpha 0.35.
//            Se dibuja al final para que el blending sea correcto (los opacos
//            ya estan en el depth buffer cuando se dibuja el cristal).
// =============================================================================
void dibujarMundo()
{
    glUniform1i(locEsEmisivo,0);   // por defecto: iluminacion normal
    glUniform1f(locAlphaObj,1.0f); // por defecto: completamente opaco
    glBindVertexArray(VAOcubo);

    // ---- Pasada 1: bloques opacos ----
    for (auto& e : mundoArray) {
        if (e.tipo==TIPO_TIERRA) continue;  // el cristal se dibuja en la pasada 3

        // Trasladar el cubo unitario a la posicion del bloque (+0.5 para centrar en la celda)
        glm::mat4 M=glm::translate(glm::mat4(1.0f),glm::vec3(e.pos)+0.5f);
        glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));

        if (e.tipo>=TIPO_LUZ_BASE&&e.tipo<=TIPO_LUZ_NAR) {
            desactivarTextura();
            glUniform1i(locEsEmisivo,1);  // emisivo: devuelve colorEmisivo sin calculo de luz
            int idx=e.tipo-TIPO_LUZ_BASE;
            glUniform3f(locColorEmisivo,COLOR_LUZ[idx].x,COLOR_LUZ[idx].y,COLOR_LUZ[idx].z);
        } else {
            glUniform1i(locEsEmisivo,0);
            activarTextura(texturaPorTipo[e.tipo]);  // textura del tipo correspondiente
            glUniform3f(locColorObj,1,1,1);          // sin tinte
            glUniform1f(locAlphaObj,1.0f);           // opaco
        }
        glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    }

    // ---- Pasada 2: bloques en caida libre ----
    // Se dibujan en su posicion continua (posY) calculada por la cinematica
    glUniform1i(locEsEmisivo,0);
    for (auto& bc : bloquesCayendo) {
        // Translate al posY actual: esta es la transformacion geometrica de la caida
        glm::mat4 M=glm::translate(glm::mat4(1.0f),
            glm::vec3(bc.posOriginal.x+0.5f, bc.posY+0.5f, bc.posOriginal.z+0.5f));
        glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));
        glUniform1i(locEsEmisivo,0);
        activarTextura(texturaPorTipo[bc.tipo]);
        glUniform3f(locColorObj,1,1,1);
        glUniform1f(locAlphaObj,1.0f);
        glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    }

    // ---- Pasada 3: cristal semitransparente (TIPO_TIERRA) ----
    // glDepthMask(GL_FALSE): el cristal no escribe en depth -> los objetos detras son visibles
    glDepthMask(GL_FALSE);
    glUniform1i(locEsEmisivo,0);
    glUniform1f(locAlphaObj,0.35f);  // alpha 0.35 para que sea semitransparente
    activarTextura(texturaPorTipo[TIPO_TIERRA]);
    glUniform3f(locColorObj,1,1,1);
    for (auto& e : mundoArray) {
        if (e.tipo!=TIPO_TIERRA) continue;
        glm::mat4 M=glm::translate(glm::mat4(1.0f),glm::vec3(e.pos)+0.5f);
        glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));
        glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    }
    glDepthMask(GL_TRUE);  // restaurar escritura en depth buffer
    glUniform1f(locAlphaObj,1.0f);  // restaurar alpha a opaco

    glBindVertexArray(0);
    dibujarFarolas();  // farolas no-voxel al final (sobre los bloques)
    glUniform1i(locEsEmisivo,0);
    desactivarTextura();
}

// =============================================================================
//  dibujarCursor()
//  Wireframe amarillo sobre la celda donde se colocaria el siguiente bloque.
//  Se dibuja sin depth test para que sea visible siempre.
// =============================================================================
void dibujarCursor()
{
    int cx,cy,cz,ax,ay,az;
    if (!raycastMundo(cx,cy,cz,ax,ay,az)) return;  // no hay bloque apuntado

    glm::vec3 centro=glm::vec3(ax+0.5f,ay+0.5f,az+0.5f);  // celda anterior = donde se colocaria
    glDisable(GL_DEPTH_TEST);   // siempre visible aunque haya algo delante
    desactivarTextura();
    glUniform1i(locEsEmisivo,0);
    glUniform1f(locAlphaObj,1.0f);

    // Color del cursor segun el tipo de bloque seleccionado
    glm::vec3 col=(tipoSeleccionado==TIPO_LUZ_BLANCA)?COLOR_LUZ[0]:
                  (tipoSeleccionado==TIPO_LUZ_NAR)?COLOR_LUZ[1]:glm::vec3(1,1,0);  // amarillo por defecto
    glUniform3fv(locColorObj,1,glm::value_ptr(col));

    glm::mat4 M=glm::translate(glm::mat4(1.0f),centro);
    M=glm::scale(M,glm::vec3(1.02f));  // ligeramente mas grande que 1 para evitar z-fighting
    glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));

    glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);  // modo alambre (wireframe)
    glLineWidth(2.0f);
    glBindVertexArray(VAOcubo);
    glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    glBindVertexArray(0);
    glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);  // restaurar modo relleno

    glEnable(GL_DEPTH_TEST);
}

// =============================================================================
//  dibujarHUD()
//  Crosshair y barra de seleccion en coordenadas NDC [-1,1].
//  Se usan matrices identidad para que los elementos ya esten en NDC.
//  Se usa esEmisivo=1 para que el HUD no se oscurezca de noche.
// =============================================================================
void dibujarHUD()
{
    glDisable(GL_DEPTH_TEST);  // el HUD siempre se dibuja encima de todo

    // Matrices identidad: las coordenadas que pasemos ya son NDC directamente
    glm::mat4 id=glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(shaderPrograma,"Mview"),1,GL_FALSE,glm::value_ptr(id));
    glUniformMatrix4fv(glGetUniformLocation(shaderPrograma,"Mproj"),1,GL_FALSE,glm::value_ptr(id));

    // esEmisivo=1: los colores del HUD son exactos, no se ven afectados por la iluminacion
    glUniform1i(locEsEmisivo,1);
    glUniform1f(locAlphaObj,1.0f);
    desactivarTextura();

    // Colores representativos de cada tipo de bloque en la barra inferior
    static const glm::vec3 coloresHUD[NUM_TIPOS]={
        {0.30f,0.30f,0.30f},  // asfalto: gris
        {0.65f,0.55f,0.42f},  // fachada: beige
        {0.45f,0.45f,0.45f},  // techo: gris medio
        {0.52f,0.46f,0.38f},  // piedra: marron
        COLOR_LUZ[0],          // luz blanca
        COLOR_LUZ[1],          // luz naranja
        {0.85f,0.80f,0.62f},  // acera: beige claro
        {0.60f,0.65f,0.70f},  // metal: gris azulado
        {0.35f,0.75f,0.95f},  // cristal: azul claro
    };

    float aw=0.06f, ah=0.085f, sep=0.010f;  // ancho, alto y separacion de cada slot
    float totalAncho=NUM_TIPOS*(aw+sep)-sep; // ancho total de la barra
    float inicioX=-totalAncho*0.5f;          // posicion X del primer slot (centrado)
    float baseY=-0.90f;                       // posicion Y de la barra (cerca del borde inferior)

    glBindVertexArray(VAOcubo);
    for (int i=0;i<NUM_TIPOS;i++) {
        float cx=inicioX+i*(aw+sep)+aw*0.5f;  // centro X del slot i
        float cy=baseY+ah*0.5f;                 // centro Y del slot
        bool sel=(i==tipoSeleccionado);
        float esc=sel?1.3f:1.0f;  // el slot seleccionado se muestra mas grande

        glm::mat4 M=glm::translate(glm::mat4(1.0f),glm::vec3(cx,cy,0));
        M=glm::scale(M,glm::vec3(aw*esc,ah*esc,0.01f));  // cubo aplanado en Z para el HUD
        glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(M));

        // Marco blanco para el slot seleccionado
        if (sel) {
            glUniform3f(locColorEmisivo,1,1,1);  // color blanco para el marco
            glPolygonMode(GL_FRONT_AND_BACK,GL_LINE); glLineWidth(3.0f);
            glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
            glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
        }
        // Relleno del slot con el color del tipo
        glUniform3fv(locColorEmisivo,1,glm::value_ptr(coloresHUD[i]));
        glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    }

    // Crosshair: dos rectanguos delgados en el centro de la pantalla
    glUniform3f(locColorEmisivo,1,1,1);  // blanco puro
    glm::mat4 Mh=glm::scale(glm::mat4(1.0f),glm::vec3(0.03f,0.003f,0.01f));  // barra horizontal
    glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(Mh));
    glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    glm::mat4 Mv=glm::scale(glm::mat4(1.0f),glm::vec3(0.003f,0.03f,0.01f));  // barra vertical
    glUniformMatrix4fv(locModelLoc,1,GL_FALSE,glm::value_ptr(Mv));
    glDrawArrays(GL_TRIANGLES,0,VERTS_CUBO);
    glBindVertexArray(0);

    glUniform1i(locEsEmisivo,0);  // restaurar modo de iluminacion normal
    glEnable(GL_DEPTH_TEST);
}

// =============================================================================
//  inicializarIluminacion()
//  Envia los uniforms de iluminacion al shader principal cada frame.
//  La intensidad ambiental cambia instantaneamente con F (dia/noche).
// =============================================================================
void inicializarIluminacion()
{
    unsigned int vL=glGetUniformLocation(shaderPrograma,"Mview");
    unsigned int pL=glGetUniformLocation(shaderPrograma,"Mproj");
    aplicarCamara(vL,pL);  // enviar las matrices de camara al shader

    glUniform3fv(locViewPos,1,glm::value_ptr(posicionCamara));  // posicion camara para el especular

    // Direccion de la luz solar: diagonal desde arriba y ligeramente desde la izquierda
    glm::vec3 luzDir=glm::normalize(glm::vec3(-0.4f,-1.0f,-0.3f));
    glUniform3fv(locLuzDir,1,glm::value_ptr(luzDir));

    // Intensidad ambiental: alta de dia (todo visible), muy baja de noche (casi oscuro)
    glUniform1f(locAmbiente,esDeDia?0.40f:0.03f);

    actualizarLucesPuntuales();  // enviar posiciones y colores de todas las luces puntuales
}

// =============================================================================
//  dibujar()  -  Todo el render de un frame en una funcion.
// =============================================================================
void dibujar(int w, int h)
{
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);  // limpiar buffers de color y profundidad

    recalcularAO();         // recalcular AO solo si el mundo cambio
    actualizarGravedad();   // detectar bloques aislados y aplicar cinematica

    // Primero la skysphere (sin depth write) para que nunca tape la escena
    unsigned int vS=glGetUniformLocation(shaderSky,"Mview");
    unsigned int pS=glGetUniformLocation(shaderSky,"Mproj");
    dibujarSky(vS,pS);

    // Shader principal para todos los bloques
    glUseProgram(shaderPrograma);
    inicializarIluminacion();

    dibujarMundo();   // bloques opacos + caida libre + cristal
    dibujarCursor();  // wireframe de la celda apuntada
    dibujarHUD();     // crosshair y barra de seleccion en NDC
}

void framebuffer_size_callback(GLFWwindow*,int w,int h) { glViewport(0,0,w,h); }

// =============================================================================
//  MAIN
// =============================================================================
int main()
{
    if (!glfwInit()) { printf("Error GLFW\n"); return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* ventana=glfwCreateWindow(ANCHO_VENTANA,ALTO_VENTANA,"Ciudad Voxel",nullptr,nullptr);
    if (!ventana) { printf("Error ventana\n"); glfwTerminate(); return -1; }
    glfwMakeContextCurrent(ventana);
    glfwSwapInterval(1);  // vsync: limitar a la frecuencia de refresco del monitor
    glfwSetFramebufferSizeCallback(ventana,framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { printf("Error GLAD\n"); return -1; }

    glEnable(GL_DEPTH_TEST);     // activar test de profundidad para ocultacion correcta
    glDisable(GL_CULL_FACE);     // desactivar culling: ver los bloques desde dentro tambien
    glEnable(GL_BLEND);          // activar mezcla de colores para el cristal transparente
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);  // formula de blending estandar
    glClearColor(0.04f,0.05f,0.10f,1.0f);  // color de fondo azul oscuro (se ve poco con la skysphere)

    // Compilar los dos programas de shader
    shaderPrograma=setShaders("shader_ciudad.vert","shader_ciudad.frag");
    if (!shaderPrograma) { printf("Error shader principal\n"); return -1; }
    shaderSky=setShaders("shader_sky.vert","shader_sky.frag");
    if (!shaderSky) { printf("Error shader sky\n"); return -1; }

    // Obtener los locations de todos los uniforms del shader principal
    // (se hace una sola vez aqui para no llamar a glGetUniformLocation en cada frame)
    glUseProgram(shaderPrograma);
    locModelLoc     =glGetUniformLocation(shaderPrograma,"Mmodel");
    locUsarTextura  =glGetUniformLocation(shaderPrograma,"usarTextura");
    locTextura      =glGetUniformLocation(shaderPrograma,"textura");
    locColorObj     =glGetUniformLocation(shaderPrograma,"colorObj");
    locLuzDir       =glGetUniformLocation(shaderPrograma,"luzDir");
    locAmbiente     =glGetUniformLocation(shaderPrograma,"ambiente");
    locViewPos      =glGetUniformLocation(shaderPrograma,"viewPos");
    locEsEmisivo    =glGetUniformLocation(shaderPrograma,"esEmisivo");
    locColorEmisivo =glGetUniformLocation(shaderPrograma,"colorEmisivo");
    locAlphaObj     =glGetUniformLocation(shaderPrograma,"alphaObj");  // alpha para el cristal

    // Obtener locations de las luces puntuales (son arrays en el shader)
    char buf[64];
    for (int i=0;i<MAX_LUCES;i++) {
        sprintf(buf,"lucesPuntuales[%d].posicion",i); locLuzPos[i]   =glGetUniformLocation(shaderPrograma,buf);
        sprintf(buf,"lucesPuntuales[%d].color",   i); locLuzColor[i] =glGetUniformLocation(shaderPrograma,buf);
        sprintf(buf,"lucesPuntuales[%d].radio",   i); locLuzRadio[i] =glGetUniformLocation(shaderPrograma,buf);
        sprintf(buf,"lucesPuntuales[%d].activa",  i); locLuzActiva[i]=glGetUniformLocation(shaderPrograma,buf);
    }

    crearGeometria();          // crear VAO del cubo y de la skysphere
    cargarTodasLasTexturas();  // cargar todas las imagenes de disco a GPU
    generarMundoInicial();     // construir la ciudad proceduralmente
    tiempoAnterior=glfwGetTime();  // inicializar el tiempo para el primer frame

    // Instrucciones en consola al arrancar
    printf("\n============================================\n");
    printf("   CIUDAD VOXEL  -  Nuria & Iago\n");
    printf("============================================\n\n");
    printf("--- CAMARA ---\n");
    printf("  C             : alternar ORBITAL / PRIMERA PERSONA\n\n");
    printf("  [ORBITAL]\n");
    printf("  Flechas / A D : girar alrededor de la ciudad\n");
    printf("  W / S         : acercar / alejar zoom\n\n");
    printf("  [PRIMERA PERSONA]\n");
    printf("  Flechas       : girar la vista (arriba/abajo/izq/der)\n");
    printf("  W / S         : avanzar / retroceder\n");
    printf("  A / D         : desplazamiento lateral\n");
    printf("  Q / E         : bajar / subir altura\n\n");
    printf("--- BLOQUES ---\n");
    printf("  1: Asfalto    2: Fachada     3: Techo\n");
    printf("  4: Piedra     5: Luz Blanca  6: Luz Naranja\n");
    printf("  7: Acera      8: Metal       9: Cristal\n\n");
    printf("  Z : colocar bloque apuntado\n");
    printf("  X : quitar bloque apuntado\n");
    printf("  Los bloques sin apoyo caen y desaparecen al tocar el suelo\n\n");
    printf("--- ILUMINACION ---\n");
    printf("  F : alternar DIA / NOCHE\n");
    printf("      Las farolas se encienden automaticamente de noche\n\n");
    printf("  ESC : salir\n");
    printf("============================================\n\n");

    // Bucle principal (identico al Sistema Solar)
    while (!glfwWindowShouldClose(ventana)) {
        processInput(ventana);  // leer teclado cada frame
        tiempo();               // actualizar delta time y mostrar FPS

        int w,h; glfwGetFramebufferSize(ventana,&w,&h);
        dibujar(w,h);           // todo el render en una sola llamada

        glfwSwapBuffers(ventana);  // intercambiar buffers front/back
        glfwPollEvents();          // procesar eventos de ventana y teclado
    }

    // Liberar todos los recursos de GPU antes de cerrar
    glDeleteVertexArrays(1,&VAOcubo); glDeleteBuffers(1,&VBOcubo); glDeleteBuffers(1,&VBO_ao);
    glDeleteVertexArrays(1,&VAOsky);  glDeleteBuffers(1,&VBOsky);
    for (int i=0;i<NUM_TIPOS;i++) if (texturaPorTipo[i]) glDeleteTextures(1,&texturaPorTipo[i]);
    if (texCieloDia)   glDeleteTextures(1,&texCieloDia);
    if (texCieloNoche) glDeleteTextures(1,&texCieloNoche);
    glDeleteProgram(shaderPrograma); glDeleteProgram(shaderSky);
    glfwDestroyWindow(ventana); glfwTerminate();
    return 0;
}
