
// glad: gestiona las funciones de OpenGL (necesario para versiones modernas)
#include <glad/glad.h>

// GLFW: crea ventanas y maneja entrada de teclado/ratón
#include <GLFW/glfw3.h>

// Librerías estándar de C++
#include <stdio.h>      // Para entrada/salida (printf, etc.)
#include <iostream>     // Para flujos de entrada/salida (cout, etc.)

// Biblioteca del curso para cargar shaders desde archivos
#include <BibliotecasCurso/lecturaShader_0_9.h>

// GLM: librería matemática para gráficos (vectores, matrices, etc.)
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>  // Para transformaciones (rotate, etc.)
#include <glm/gtc/type_ptr.hpp>           // Para convertir glm a punteros de OpenGL

// Incluimos el archivo que contiene los vértices de la esfera
#include "esfera.h"

// Función que procesa la entrada del teclado (SOLO TECLA ESCAPE)
void processInput(GLFWwindow* window);

//Constantes globales

// Dimensiones de la ventana (ancho y alto en píxeles)
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

//Variables globales

// Declaración externa de la función que carga los shaders
extern GLuint setShaders(const char* nVertx, const char* nFrag);

// Identificador del programa de shaders
GLuint shaderProgram;

// Vertex Array Objects (VAOs)
unsigned int VAOEjes;      // Para los ejes de coordenadas
unsigned int VAOEsfera;    // Para la esfera

// Vertex Buffer Objects (VBOs)
unsigned int VBOEsfera;    // Solo necesitamos VBO para la esfera (el de ejes es local)

// processInput, Procesa la entrada del teclado (SOLO TECLA ESCAPE)

void processInput(GLFWwindow* window)
{
    // Si se presiona ESC, cerramos la ventana
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

}

// dibujaEjes, Crea los buffers para dibujar los ejes de coordenadas
// Los ejes ayudan a visualizar la orientación en el espacio 3D
// Cada eje es una línea blanca desde el origen hasta 0.5 unidades

void dibujaEjes()
{
    // Variable local para el VBO de los ejes
    unsigned int VBO;

    // Definimos los vértices para los ejes (TODOS EN BLANCO)
    // Cada vértice tiene: posición (x,y,z) + color (r,g,b) = 6 floats
    float vertices[] = {
        // EJE X - línea desde (0,0,0) hasta (0.5,0,0)
        0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,  // Origen (blanco)
        0.5f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,  // Punto en X positivo (blanco)

        // EJE Y - línea desde (0,0,0) hasta (0,0.5,0)
        0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,  // Origen (blanco)
        0.0f, 0.5f, 0.0f,    1.0f, 1.0f, 1.0f,  // Punto en Y positivo (blanco)

        // EJE Z - línea desde (0,0,0) hasta (0,0,0.5)
        0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,  // Origen (blanco)
        0.0f, 0.0f, 0.5f,    1.0f, 1.0f, 1.0f,  // Punto en Z positivo (blanco)

        // Línea al punto (0.5,0.5,0.5) (blanco)
        0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,  // Origen
        0.5f, 0.5f, 0.5f,    1.0f, 1.0f, 1.0f   // Punto (0.5,0.5,0.5)
    };

    // PASO 1: Generar un Vertex Array Object (VAO)
    // El VAO almacena la configuración de los atributos de los vértices
    glGenVertexArrays(1, &VAOEjes);

    // PASO 2: Generar un Vertex Buffer Object (VBO)
    // El VBO almacena los datos de los vértices en la GPU
    glGenBuffers(1, &VBO);

    // PASO 3: Vincular el VAO (activarlo)
    // Todas las operaciones de configuración de atributos se guardarán en este VAO
    glBindVertexArray(VAOEjes);

    // PASO 4: Vincular el VBO (activarlo) y copiar los datos a la GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // GL_ARRAY_BUFFER: indica que es un buffer de vértices
    // sizeof(vertices): tamaño en bytes de nuestros datos
    // vertices: puntero a nuestros datos
    // GL_STATIC_DRAW: los datos no cambiarán (son estáticos)
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // PASO 5: Configurar cómo se interpretan los atributos de los vértices

    // Atributo 0: POSICIÓN (3 floats)
    // Parámetros:
    //   0 - índice del atributo (debe coincidir con layout(location=0) en el shader)
    //   3 - número de componentes (x, y, z)
    //   GL_FLOAT - tipo de dato
    //   GL_FALSE - no normalizar
    //   6 * sizeof(float) - stride (bytes entre vértices consecutivos)
    //   (void*)0 - offset del primer componente
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);  // Habilitar el atributo

    // Atributo 1: COLOR (3 floats)
    // El offset es 3 * sizeof(float) porque después de la posición (3 floats) vienen los colores
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // PASO 6: Limpiar (desvincular) para evitar modificaciones accidentales
    glBindBuffer(GL_ARRAY_BUFFER, 0);  // Desvincular VBO
    glBindVertexArray(0);              // Desvincular VAO

    // Nota: No eliminamos el VBO aquí porque lo necesitaremos para dibujar
    // Se eliminará al final del programa en la limpieza
}

// dibujaEsfera, Crea los buffers para dibujar la esfera usando el array vertices_esfera definido en esfera.h

// El array vertices_esfera tiene la siguiente estructura por vértice: [POSICIÓN: 3 floats] 
// [TEXTURA: 2 floats] [NORMAL: 3 floats] = 8 floats

void dibujaEsfera()
{
    // PASO 1: Generar VAO y VBO para la esfera
    glGenVertexArrays(1, &VAOEsfera);
    glGenBuffers(1, &VBOEsfera);

    // PASO 2: Vincular el VAO de la esfera
    glBindVertexArray(VAOEsfera);

    // PASO 3: Vincular el VBO y copiar los datos de la esfera a la GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBOEsfera);
    // vertices_esfera está definido en esfera.h
    // sizeof(vertices_esfera) calcula automáticamente el tamaño total en bytes
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

    // La estructura de cada vértice en el array es:[POSICIÓN: 3 floats] [TEXTURA: 2 floats] [NORMAL: 3 floats]
    // Total: 8 floats por vértice

    // Atributo 0: POSICIÓN (x, y, z)
    // - Índice: 0 (coincide con layout(location=0) en shader.vert)
    // - 3 componentes
    // - Tipo: GL_FLOAT
    // - Normalizado: GL_FALSE
    // - Stride: 8 * sizeof(float) (bytes entre vértices)
    // - Offset: 0 (la posición está al principio del vértice)

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(0));
    glEnableVertexAttribArray(0);  // Habilitar atributo de posición

    // Atributo 1: NORMAL (nx, ny, nz)
    // En esta versión simple no usamos las normales, pero las configuramos
    // por si más adelante queremos usarlas.
    // - Índice: 1 (coincide con layout(location=1) en shader.vert)
    // - 3 componentes
    // - Stride: 8 * sizeof(float)
    // - Offset: 5 * sizeof(float) (saltamos posición(3) + textura(2))

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(1);  // Habilitar atributo de normal

    // Atributo 2: COLOR/TEXTCOORD (r, g, b)
    // NOTA IMPORTANTE: En el array de la esfera, después de la posición vienen
    // coordenadas de textura (2 floats), NO colores.
    // Pero en nuestro shader simple, estamos usando location=2 para color.
    // Esto significa que el shader interpretará las coordenadas de textura como si fueran colores.
    // - Índice: 2 (coincide con layout(location=1) en shader.vert)
    // - 2 componentes de textura
    // - Stride: 8 * sizeof(float)
    // - Offset: 3 * sizeof(float) (saltamos las 3 coordenadas de posición)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);  // Habilitar atributo de color

    // PASO 4: Limpiar (desvincular)
    //glBindBuffer(GL_ARRAY_BUFFER, 0);  // Desvincular VBO
    glBindVertexArray(0);              // Desvincular VAO
}

// openGlInit, Configura los parámetros iniciales de OpenGL

void openGlInit()
{
    // Configurar el valor inicial del buffer de profundidad (z-buffer)
    // 1.0 es el valor máximo (más lejano)
    glClearDepth(1.0f);

    // Configurar el color de fondo de la ventana (negro)
    // Los 4 valores son: Rojo, Verde, Azul, Alpha (transparencia)
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    // Habilitar el test de profundidad (z-buffer)
    // Esto hace que los objetos más cercanos tapen a los más lejanos
    glEnable(GL_DEPTH_TEST);

    // Habilitar el ocultamiento de caras (culling)
    // Mejora el rendimiento al no dibujar las caras que no vemos
    glEnable(GL_CULL_FACE);

    // Especificar qué caras ocultar: GL_BACK = las caras traseras
    glCullFace(GL_BACK);

    // Definir la orientación de las caras frontales
    // GL_CCW = Counter-ClockWise (sentido antihorario)
    // Los vértices deben estar en sentido antihorario para ser visibles
    glFrontFace(GL_CCW);
}

// main, Punto de entrada del programa

int main()
{
    // ===== INICIALIZACIÓN DE GLFW =====

    // Inicializar la librería GLFW
    glfwInit();

    // Configurar las pistas (hints) para la ventana de GLFW
    // Versión mayor de OpenGL: 3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    // Versión menor de OpenGL: 3 (OpenGL 3.3)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // Usar el perfil core (funciones modernas, sin compatibilidad hacia atrás)
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // ===== CREACIÓN DE LA VENTANA =====

    // Crear la ventana con las dimensiones especificadas
    // Parámetros: ancho, alto, título, NULL (monitor), NULL (compartir contexto)
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
        "Esfera 3D", NULL, NULL);

    // Verificar si la ventana se creó correctamente
    if (window == NULL) {
        std::cout << "ERROR: No se pudo crear la ventana GLFW" << std::endl;
        glfwTerminate();  // Terminar GLFW
        return -1;        // Salir con error
    }

    // Hacer que el contexto de OpenGL de esta ventana sea el actual
    // El contexto contiene todo el estado de OpenGL
    glfwMakeContextCurrent(window);

    // ===== INICIALIZACIÓN DE GLAD =====

    // Cargar todas las funciones de OpenGL usando GLAD
    // glfwGetProcAddress obtiene las direcciones de las funciones específicas del sistema
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "ERROR: No se pudo inicializar GLAD" << std::endl;
        return -1;
    }

    // ===== CONFIGURACIÓN INICIAL DE OPENGL =====

    // Llamar a nuestra función de inicialización
    openGlInit();

    // ===== CARGA DE SHADERS =====

    // Cargar y compilar los shaders desde archivos
    // setShaders es una función de la biblioteca del curso
    // Devuelve el ID del programa de shaders
    shaderProgram = setShaders("shader.vert", "shader.frag");

    // Verificar si los shaders se cargaron correctamente
    if (shaderProgram == 0) {
        std::cout << "ERROR: No se pudieron cargar los shaders" << std::endl;
        return -1;
    }

    // ===== CREACIÓN DE LA GEOMETRÍA =====

    // Crear los buffers para los ejes
    dibujaEjes();

    // Crear los buffers para la esfera
    dibujaEsfera();
 
    // ===== BUCLE PRINCIPAL (GAME LOOP) =====
    // Este bucle se ejecuta hasta que cerramos la ventana

    while (!glfwWindowShouldClose(window))
    {
        // ===== ENTRADA =====
        // Procesar la entrada del teclado (llamamos a nuestra función)
        processInput(window);

        // ===== LIMPIEZA DEL BUFFER =====
        // Limpiar el buffer de color (pantalla) y el buffer de profundidad (z-buffer)
        // GL_COLOR_BUFFER_BIT: limpia la pantalla con glClearColor
        // GL_DEPTH_BUFFER_BIT: reinicia el z-buffer
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // ===== ACTIVAR SHADERS =====
        // Decirle a OpenGL que use nuestro programa de shaders
        glUseProgram(shaderProgram);

        // ===== ENVIAR MATRIZ DE TRANSFORMACIÓN (ESTÁTICA) =====
        // Obtenemos la ubicación del uniform "transform" en el shader
        glm::mat4 transform = glm::mat4(1.0f);

        float timeValue = glfwGetTime();

        transform = glm::rotate(transform, timeValue, glm::vec3(0.0f, 1.0f, 0.0f));
        unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");

        // Enviamos la matriz transform (que ya calculamos fuera del bucle)
        // Parámetros: ubicación, cantidad, transponer, puntero a los datos
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

        // ===== DIBUJAR LA ESFERA EN MODO WIREFRAME =====

        // Calcular cuántos vértices tiene la esfera
        // Total de floats / 8 floats por vértice
        int numVertices = sizeof(vertices_esfera) / (sizeof(float) * 8);

        // ACTIVAR MODO LÍNEAS (wireframe) para ver solo los bordes de los triángulos
        // GL_FRONT_AND_BACK: aplica a ambas caras del polígono
        // GL_LINE: dibuja solo las líneas (bordes)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        // Vincular el VAO de la esfera (activar su configuración)
        glBindVertexArray(VAOEsfera);

        // Dibujar la esfera
        // GL_TRIANGLES: dibujar triángulos (cada 3 vértices forman un triángulo)
        // 0: empezar desde el vértice 0
        // numVertices: número total de vértices a dibujar
        glDrawArrays(GL_TRIANGLES, 0, numVertices);

        // ===== DIBUJAR LOS EJES =====

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        // Vincular el VAO de los ejes
        glBindVertexArray(VAOEjes);

        // Dibujar los ejes
        // GL_LINES: dibujar líneas (cada 2 vértices forman una línea)
        // 0: empezar desde el vértice 0
        // 6: número total de vértices (tenemos 6 vértices = 3 líneas)
        glDrawArrays(GL_LINES, 0, 6);

        // Desvincular el VAO (buena práctica, aunque no siempre necesario)
        glBindVertexArray(0);

        // ===== INTERCAMBIO DE BUFFERS Y EVENTOS =====

        // Intercambiar el buffer trasero con el delantero (double buffering)
        // Esto evita el parpadeo
        glfwSwapBuffers(window);

        // Procesar eventos (teclado, ratón, etc.)
        glfwPollEvents();
    }

    // ===== LIMPIEZA FINAL =====
    // Liberar todos los recursos antes de salir

    // Eliminar los VAOs
    glDeleteVertexArrays(1, &VAOEjes);
    glDeleteVertexArrays(1, &VAOEsfera);

    // Eliminar los VBOs
    glDeleteBuffers(1, &VBOEsfera);

    // Eliminar el programa de shaders
    glDeleteProgram(shaderProgram);

    // Terminar GLFW
    glfwTerminate();

    // El programa terminó correctamente
    return 0;
}