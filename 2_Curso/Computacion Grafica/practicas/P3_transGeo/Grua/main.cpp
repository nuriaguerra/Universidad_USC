// =============================================================================
//  grua.cpp  -  Grua movil
// Nuria Guerra Casal
// Iago Leis Fernández
// =============================================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <BibliotecasCurso/lecturaShader_0_9.h>

#include <iostream>
#include <vector>
#include <string>

#define _USE_MATH_DEFINES
#include <math.h>

// =============================================================================
//  CONSTANTES
// =============================================================================
static const int   ANCHO_VENTANA = 1280;
static const int   ALTO_VENTANA = 720;
static const float GradosToRadianes = (float)M_PI / 180.0f;
static const int   TILES_LADO = 20; // Cuadricula suelo
static const float TAM_TILE = 5.0f; // Tamaño cuadrado suelo

// Limite inferior del brazo: no puede bajar mas alla del cuerpo de la grua
static const float BRAZO_ANGULO_MIN = -60.0f;
static const float BRAZO_ANGULO_MAX = 80.0f;

// Angulo maximo de giro visual de las ruedas delanteras
static const float RUEDA_GIRO_MAX = 30.0f;

// =============================================================================
//  ESTRUCTURA OBJETO
// =============================================================================
typedef struct {
    float px, py, pz;
    float angulo_trans;
    float velocidad;
    float sx, sy, sz;
    unsigned int VAO;
} objeto;

// =============================================================================
//  OBJETOS DE LA GRUA
// =============================================================================
objeto base = { 0.0f,  1.5f,  0.5f,   0.0f,  0.0f,  10.0f, 2.0f, 4.0f,  0 };
objeto cabina = { 5.0f,  1.0f,  0.0f,   0.0f,  0.0f,   2.0f, 3.0f, 4.2f,  0 };
objeto Articulacion = { -0.4f,  1.0f,  0.0f,  35.0f,  0.0f,   2.0f, 2.0f, 2.0f,  0 };
objeto Brazo = { 0.0f,  3.0f,  0.0f,   0.0f,  0.0f,   0.5f, 6.0f, 0.5f,  0 };

// =============================================================================
//  VARIABLES GLOBALES DE TIEMPO
// =============================================================================
double currentTime = 0.0;
double lastTime = 0.0;
double lapsoTime = 0.0;
int    nbFrames = 0;

// =============================================================================
//  VARIABLES DE CAMARA
// =============================================================================
float alpha = 0.0f;
float beta = 0.3f;
float distCamara = 30.0f;

enum ModoCamara { PRIMERA_PERSONA, TERCERA_PERSONA, CENITAL };
ModoCamara modoCamara = TERCERA_PERSONA;

// =============================================================================
//  VARIABLES DE ANIMACION
// =============================================================================
float angleWheel = 0.0f;  // rotacion acumulada de rodadura
float anguloGiro = 0.0f;  // angulo de direccion de las ruedas delanteras

// =============================================================================
//  SHADERS Y UNIFORMS
// =============================================================================
GLuint shaderPrograma = 0;
GLint  MmodelLoc = -1;
GLint  MviewLoc = -1;
GLint  MprojLoc = -1;
GLint  colorLoc = -1;
GLint  luzDirLoc = -1;
GLint  ambienteLoc = -1;

glm::mat4 Mmodel;
glm::mat4 Mview;
glm::mat4 Mproj;
glm::mat4 TempStack;

// =============================================================================
//  VAOs / VBOs
// =============================================================================
GLuint  VAOcubo = 0;
GLuint  VBOcubo = 0;
GLuint  VAOesfera = 0;
GLuint  VBOesfera = 0;
GLsizei numVertsEsfera = 0;

// =============================================================================
//  Cubo centrado en el origen
//  Layout: vec3 posicion + vec3 normal = 6 floats por vertice, 36 vertices
// =============================================================================
static void crearVAOcubo() {
    float v[] = {
        // Cara trasera (Z-)
        -0.5f,-0.5f,-0.5f, 0,0,-1,   0.5f,-0.5f,-0.5f, 0,0,-1,   0.5f, 0.5f,-0.5f, 0,0,-1,
         0.5f, 0.5f,-0.5f, 0,0,-1,  -0.5f, 0.5f,-0.5f, 0,0,-1,  -0.5f,-0.5f,-0.5f, 0,0,-1,
         // Cara delantera (Z+)
         -0.5f,-0.5f, 0.5f, 0,0, 1,   0.5f,-0.5f, 0.5f, 0,0, 1,   0.5f, 0.5f, 0.5f, 0,0, 1,
          0.5f, 0.5f, 0.5f, 0,0, 1,  -0.5f, 0.5f, 0.5f, 0,0, 1,  -0.5f,-0.5f, 0.5f, 0,0, 1,
          // Cara izquierda (X-)
          -0.5f, 0.5f, 0.5f,-1,0,0,  -0.5f, 0.5f,-0.5f,-1,0,0,  -0.5f,-0.5f,-0.5f,-1,0,0,
          -0.5f,-0.5f,-0.5f,-1,0,0,  -0.5f,-0.5f, 0.5f,-1,0,0,  -0.5f, 0.5f, 0.5f,-1,0,0,
          // Cara derecha (X+)
           0.5f, 0.5f, 0.5f, 1,0,0,   0.5f, 0.5f,-0.5f, 1,0,0,   0.5f,-0.5f,-0.5f, 1,0,0,
           0.5f,-0.5f,-0.5f, 1,0,0,   0.5f,-0.5f, 0.5f, 1,0,0,   0.5f, 0.5f, 0.5f, 1,0,0,
           // Cara inferior (Y-)
           -0.5f,-0.5f,-0.5f, 0,-1,0,   0.5f,-0.5f,-0.5f, 0,-1,0,   0.5f,-0.5f, 0.5f, 0,-1,0,
            0.5f,-0.5f, 0.5f, 0,-1,0,  -0.5f,-0.5f, 0.5f, 0,-1,0,  -0.5f,-0.5f,-0.5f, 0,-1,0,
            // Cara superior (Y+)
            -0.5f, 0.5f,-0.5f, 0,1,0,   0.5f, 0.5f,-0.5f, 0,1,0,   0.5f, 0.5f, 0.5f, 0,1,0,
             0.5f, 0.5f, 0.5f, 0,1,0,  -0.5f, 0.5f, 0.5f, 0,1,0,  -0.5f, 0.5f,-0.5f, 0,1,0,
    };
    glGenVertexArrays(1, &VAOcubo);
    glGenBuffers(1, &VBOcubo);
    glBindVertexArray(VAOcubo);
    glBindBuffer(GL_ARRAY_BUFFER, VBOcubo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    base.VAO = VAOcubo;
    cabina.VAO = VAOcubo;
    Brazo.VAO = VAOcubo;
}



// =============================================================================
//  Esfera para la Articulacion
// =============================================================================
static void crearVAOesfera(int stacks = 16, int slices = 16, float radio = 0.5f) {
    std::vector<float> verts;
    float dStack = (float)M_PI / stacks;
    float dSlice = 2.0f * (float)M_PI / slices;

    for (int i = 0; i < stacks; i++) {
        float phi0 = -(float)M_PI / 2.0f + i * dStack;
        float phi1 = -(float)M_PI / 2.0f + (i + 1) * dStack;

        for (int j = 0; j < slices; j++) {
            float theta0 = j * dSlice;
            float theta1 = (j + 1) * dSlice;

            glm::vec3 p00 = { cosf(phi0) * cosf(theta0), sinf(phi0), cosf(phi0) * sinf(theta0) };
            glm::vec3 p10 = { cosf(phi1) * cosf(theta0), sinf(phi1), cosf(phi1) * sinf(theta0) };
            glm::vec3 p01 = { cosf(phi0) * cosf(theta1), sinf(phi0), cosf(phi0) * sinf(theta1) };
            glm::vec3 p11 = { cosf(phi1) * cosf(theta1), sinf(phi1), cosf(phi1) * sinf(theta1) };

            verts.insert(verts.end(), { p00.x * radio, p00.y * radio, p00.z * radio, p00.x, p00.y, p00.z });
            verts.insert(verts.end(), { p10.x * radio, p10.y * radio, p10.z * radio, p10.x, p10.y, p10.z });
            verts.insert(verts.end(), { p11.x * radio, p11.y * radio, p11.z * radio, p11.x, p11.y, p11.z });
            verts.insert(verts.end(), { p00.x * radio, p00.y * radio, p00.z * radio, p00.x, p00.y, p00.z });
            verts.insert(verts.end(), { p11.x * radio, p11.y * radio, p11.z * radio, p11.x, p11.y, p11.z });
            verts.insert(verts.end(), { p01.x * radio, p01.y * radio, p01.z * radio, p01.x, p01.y, p01.z });
        }
    }
    numVertsEsfera = (GLsizei)(verts.size() / 6);

    glGenVertexArrays(1, &VAOesfera);
    glGenBuffers(1, &VBOesfera);
    glBindVertexArray(VAOesfera);
    glBindBuffer(GL_ARRAY_BUFFER, VBOesfera);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    Articulacion.VAO = VAOesfera;
}

// =============================================================================
//  TIEMPO
// =============================================================================
void tiempo() {
    static float unSegundo = 0;
    currentTime = glfwGetTime();
    nbFrames++;
    lapsoTime = currentTime - lastTime;
    unSegundo += (float)lapsoTime;
    if (unSegundo >= 1.0f) {
        printf("%f frame/s\n", (double)nbFrames);
        nbFrames = 0;
        unSegundo = 0;
    }
    lastTime = currentTime;
}

// =============================================================================
//  MOVIMIENTO
// =============================================================================
void movimiento() {
    base.px += base.velocidad * sinf(base.angulo_trans * GradosToRadianes) * (float)lapsoTime; // El movimiento se calcula en funcion del angulo de direccion
    base.pz += base.velocidad * cosf(base.angulo_trans * GradosToRadianes) * (float)lapsoTime;

    angleWheel += base.velocidad * 0.1f;
    if (angleWheel > 360.0f) angleWheel -= 360.0f;
    if (angleWheel < -360.0f) angleWheel += 360.0f;

    // Friccion
    if (base.velocidad > 0.0f)
        base.velocidad = fmaxf(0.0f, base.velocidad - 2.0f * (float)lapsoTime);
    else if (base.velocidad < 0.0f)
        base.velocidad = fminf(0.0f, base.velocidad + 2.0f * (float)lapsoTime);

    // Las ruedas delanteras vuelven al centro cuando no se gira
    if (glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_A) != GLFW_PRESS &&
        glfwGetKey(glfwGetCurrentContext(), GLFW_KEY_D) != GLFW_PRESS) {
        if (anguloGiro > 0.0f) anguloGiro = fmaxf(0.0f, anguloGiro - 60.0f * (float)lapsoTime);
        if (anguloGiro < 0.0f) anguloGiro = fminf(0.0f, anguloGiro + 60.0f * (float)lapsoTime);
    }
}

// =============================================================================
//  TECLADO
// =============================================================================
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) beta += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) beta -= 0.01f;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) alpha += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) alpha -= 0.01f;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) base.velocidad += 0.2f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) base.velocidad -= 0.2f;

    if (base.velocidad > 20.0f) base.velocidad = 15.0f;
    if (base.velocidad < -20.0f) base.velocidad = -15.0f;

    if (fabsf(base.velocidad) > 0.01f) {
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            base.angulo_trans += 0.5f;
            anguloGiro = fminf(anguloGiro + 2.0f, RUEDA_GIRO_MAX);
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            base.angulo_trans -= 0.5f;
            anguloGiro = fmaxf(anguloGiro - 2.0f, -RUEDA_GIRO_MAX);
        }
    }

    // Brazo limitado para que no baje por debajo del cuerpo de la grua
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
        Articulacion.angulo_trans = fminf(Articulacion.angulo_trans + 0.1f, BRAZO_ANGULO_MAX);
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
        Articulacion.angulo_trans = fmaxf(Articulacion.angulo_trans - 0.1f, BRAZO_ANGULO_MIN);

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) modoCamara = PRIMERA_PERSONA;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) modoCamara = TERCERA_PERSONA;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) modoCamara = CENITAL;
}

// =============================================================================
//  CAMARA
// =============================================================================
glm::mat4 obtenerVista() {
    float rad = base.angulo_trans * GradosToRadianes; // Posicion del centro de la grua (base) y vector frontal segun su angulo de direccion
    glm::vec3 posVehiculo = glm::vec3(base.px, base.py, base.pz);
    glm::vec3 frente = glm::vec3(sinf(rad), 0.0f, cosf(rad));

    switch (modoCamara) {

    case PRIMERA_PERSONA: {
        // La camara se situa ligeramente por encima del centro de la grua, mirando hacia el frente
        glm::vec3 ojo = posVehiculo + glm::vec3(0.0f, 3.5f, 0.0f) + frente * 1.0f;
        glm::vec3 mira = ojo + frente;
        return glm::lookAt(ojo, mira, glm::vec3(0, 1, 0));
    }

    case TERCERA_PERSONA: {
        // La camara se situa detras y por encima de la grua, mirando hacia el centro de la grua
        glm::vec3 offset = glm::vec3(
            distCamara * cosf(beta) * sinf(alpha),
            distCamara * sinf(beta),
            distCamara * cosf(beta) * cosf(alpha)
        );
        glm::vec3 ojo = posVehiculo + offset;
        glm::vec3 mira = posVehiculo + glm::vec3(0, 1, 0);
        return glm::lookAt(ojo, mira, glm::vec3(0, 1, 0));
    }

    case CENITAL:
        // La camara se situa en vertical sobre la grua, mirando hacia abajo
    default: {
        glm::vec3 ojo = glm::vec3(0.0f, 70.0f, 0.1f);
        glm::vec3 mira = glm::vec3(0.0f, 0.0f, 0.0f);
        return glm::lookAt(ojo, mira, glm::vec3(0, 1, 0));
    }
    }
}

// =============================================================================
//  SUELO MODULAR 
// =============================================================================
void dibujarSuelo() {
    float mitad = (TILES_LADO * TAM_TILE) / 2.0f;

    for (int fila = 0; fila < TILES_LADO; fila++) {
        for (int col = 0; col < TILES_LADO; col++) {

            bool claro = (fila + col) % 2 == 0;
            glm::vec3 colorTile = claro
                ? glm::vec3(0.55f, 0.62f, 0.45f)
                : glm::vec3(0.38f, 0.44f, 0.30f);

            float px = -mitad + col * TAM_TILE + TAM_TILE * 0.5f;
            float pz = -mitad + fila * TAM_TILE + TAM_TILE * 0.5f;

            Mmodel = glm::mat4(1.0f);
            Mmodel = glm::translate(Mmodel, glm::vec3(px, 0.0f, pz));
            Mmodel = glm::scale(Mmodel, glm::vec3(TAM_TILE, 0.1f, TAM_TILE));

            glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
            glUniform3fv(colorLoc, 1, glm::value_ptr(colorTile));
            glBindVertexArray(VAOcubo);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
    }
}

// =============================================================================
//  GRUA
// =============================================================================
void dibujarGrua() {

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Asegura que se dibuje relleno (no solo lineas) aunque se cambie el modo de poligono para las ruedas

    // ---- BASE ----
    Mmodel = glm::mat4(1.0f); // Partimos de la matriz identidad para cada objeto, y vamos acumulando las transformaciones segun la jerarquia de la grua
    Mmodel = glm::translate(Mmodel, glm::vec3(base.px, base.py, base.pz));
    Mmodel = glm::rotate(Mmodel,
        (float)((base.angulo_trans - 90) * GradosToRadianes),
        glm::vec3(0.0f, 1.0f, 0.0f));

    TempStack = Mmodel;

    Mmodel = glm::scale(Mmodel, glm::vec3(base.sx, base.sy, base.sz));
    glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(1.0f, 0.5f, 0.0f)));
    glBindVertexArray(base.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // ---- CABINA ----
    Mmodel = TempStack;
    Mmodel = glm::translate(Mmodel, glm::vec3(cabina.px, cabina.py, cabina.pz));
    Mmodel = glm::rotate(Mmodel, cabina.angulo_trans * GradosToRadianes, glm::vec3(1.0f, 0.0f, 0.0f));
    Mmodel = glm::scale(Mmodel, glm::vec3(cabina.sx, cabina.sy, cabina.sz));
    glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.95f, 0.80f, 0.10f)));
    glBindVertexArray(cabina.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // ---- ARTICULACION ----
    Mmodel = TempStack;
    Mmodel = glm::translate(Mmodel, glm::vec3(Articulacion.px, Articulacion.py, Articulacion.pz));
    Mmodel = glm::rotate(Mmodel, Articulacion.angulo_trans * GradosToRadianes, glm::vec3(1.0f, 0.0f, 0.0f));

    glm::mat4 TempArticulacion = Mmodel;

    Mmodel = glm::scale(Mmodel, glm::vec3(Articulacion.sx, Articulacion.sy, Articulacion.sz));
    glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.20f, 0.20f, 0.80f)));
    glBindVertexArray(Articulacion.VAO);
    glDrawArrays(GL_TRIANGLES, 0, numVertsEsfera);

    // ---- BRAZO ----
    Mmodel = TempArticulacion;
    Mmodel = glm::translate(Mmodel, glm::vec3(Brazo.px, Brazo.py, Brazo.pz));
    Mmodel = glm::rotate(Mmodel, Brazo.angulo_trans * GradosToRadianes, glm::vec3(1.0f, 0.0f, 0.0f));
    Mmodel = glm::scale(Mmodel, glm::vec3(Brazo.sx, Brazo.sy, Brazo.sz));
    glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.80f, 0.40f, 0.05f)));
    glBindVertexArray(Brazo.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // ---- RUEDAS ----
    // Ruedas traseras (indices 0 y 1): solo rodadura
    // Ruedas delanteras (indices 2 y 3): rodadura + giro de direccion en Y
    struct PosRueda { float ox, oy, oz; };
    static const PosRueda ruedas[4] = {
        {-3.0f, -1.0f, -1.6f},   // trasera izquierda
        {-3.0f, -1.0f,  1.6f},   // trasera derecha
        { 3.0f, -1.0f, -1.6f},   // delantera izquierda
        { 3.0f, -1.0f,  1.6f},   // delantera derecha
    };

    for (int i = 0; i < 4; i++) {
        Mmodel = TempStack;
        Mmodel = glm::translate(Mmodel, glm::vec3(ruedas[i].ox, ruedas[i].oy, ruedas[i].oz));

        // Las ruedas delanteras (i >= 2) giran en Y segun la direccion
        if (i >= 2)
            Mmodel = glm::rotate(Mmodel, anguloGiro * GradosToRadianes, glm::vec3(0.0f, 1.0f, 0.0f));

        // Todas las ruedas ruedan en Z segun la velocidad
        Mmodel = glm::rotate(Mmodel, -angleWheel * GradosToRadianes, glm::vec3(0.0f, 0.0f, 1.0f));
        Mmodel = glm::scale(Mmodel, glm::vec3(1.0f, 1.0f, 1.0f));
        glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
        glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.10f, 0.10f, 0.10f)));
        glBindVertexArray(VAOcubo);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
}

// =============================================================================
//  CALLBACK RESIZE
// =============================================================================
// Ajusta el viewport al nuevo tamaño de la ventana
void framebuffer_size_callback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

// =============================================================================
//  MAIN
// =============================================================================
int main() {

    // creacion de ventana y contexto OpenGL
    if (!glfwInit()) { printf("Error GLFW\n"); return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(ANCHO_VENTANA, ALTO_VENTANA,
        "Grua Movil - OpenGL", nullptr, nullptr);
    if (!window) { printf("Error ventana\n"); glfwTerminate(); return -1; }

    // configuracion OpenGL
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // carga de funciones OpenGL con GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Error GLAD\n"); return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // compilacion de shaders
    shaderPrograma = setShaders("shader.vert", "shader.frag");
    if (shaderPrograma == 0) {
        printf("Error: no se pudieron cargar los shaders.\n");
        return -1;
    }

    // Obtencion de ubicacion de uniforms
    MmodelLoc = glGetUniformLocation(shaderPrograma, "Mmodel");
    MviewLoc = glGetUniformLocation(shaderPrograma, "Mview");
    MprojLoc = glGetUniformLocation(shaderPrograma, "Mproj");
    colorLoc = glGetUniformLocation(shaderPrograma, "colorObj");
    luzDirLoc = glGetUniformLocation(shaderPrograma, "luzDir");
    ambienteLoc = glGetUniformLocation(shaderPrograma, "ambiente");

    // Creacion de VAOs y VBOs
    crearVAOcubo();
    crearVAOesfera();

    lastTime = glfwGetTime();

    // Instrucciones por terminal
    printf("=== GRUA MOVIL ===\n");
    printf("W / S     - Acelerar / Frenar\n");
    printf("A / D     - Girar izquierda / derecha\n");
    printf("K / L     - Subir / bajar brazo\n");
    printf("Cursores  - Orbitar camara\n");
    printf("1 / 2 / 3 - Camara 1a persona / 3a persona / Cenital\n");
    printf("ESC       - Salir\n");

    while (!glfwWindowShouldClose(window)) {

        // Actualizacion de tiempo y movimiento
        tiempo();
        processInput(window);
        movimiento();

        glClearColor(0.53f, 0.75f, 0.90f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderPrograma);

        // Ajuste de matrices de proyeccion y vista
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        float aspecto = (h > 0) ? (float)w / (float)h : 1.0f;
        Mproj = glm::perspective(glm::radians(60.0f), aspecto, 0.1f, 500.0f);
        glUniformMatrix4fv(MprojLoc, 1, GL_FALSE, glm::value_ptr(Mproj));

        Mview = obtenerVista();
        glUniformMatrix4fv(MviewLoc, 1, GL_FALSE, glm::value_ptr(Mview));

        // Ajuste de luz direccional y ambiente
        glm::vec3 luzDir = glm::normalize(glm::vec3(-0.4f, -1.0f, -0.5f));
        glUniform3fv(luzDirLoc, 1, glm::value_ptr(luzDir));
        glUniform1f(ambienteLoc, 0.35f);

        dibujarSuelo();
        dibujarGrua();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAOcubo);
    glDeleteBuffers(1, &VBOcubo);
    glDeleteVertexArrays(1, &VAOesfera);
    glDeleteBuffers(1, &VBOesfera);
    glDeleteProgram(shaderPrograma);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}