// ============================================================
// main.cpp  — Cubo “dos pases” con transparencia
//
// Objetivo visual:
//  - 1er pase: cubo en modo RELLENO (FILL) azul y TRANSPARENTE
//  - 2º pase: el mismo cubo en modo LÍNEAS (LINE) blanco, por encima
//
// Claves del ejercicio:
//  - Activar BLENDING para la transparencia (alpha)
//  - Mantener DEPTH_TEST para el relleno (para que se oculte lo que toca)
//  - En el relleno, NO escribir en el z-buffer (glDepthMask(GL_FALSE))
//    para que el pase de líneas no quede “tapado” por el relleno.
// ============================================================

#include <glad/glad.h>     // GLAD: carga las funciones de OpenGL modernas
#include <GLFW/glfw3.h>    // GLFW: ventana, contexto OpenGL, input (teclado/ratón)
#include <iostream>
#include <BibliotecasCurso/lecturaShader_0_9.h> // setShaders(): compila/linka shaders

// GLM: librería de matemáticas (vectores y matrices como en OpenGL)
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp> // rotate/translate/perspective
#include <glm/gtc/type_ptr.hpp>         // value_ptr() para pasar matrices a OpenGL

// Tamaño de ventana
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

// setShaders viene del curso (extern porque se implementa en otra unidad)
extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram = 0; // ID del programa de shaders

// Identificadores OpenGL:
// VAO: guarda la configuración de atributos de vértice
// VBO: buffer con los datos de vértices en la GPU
unsigned int VAOCubo = 0, VBOCubo = 0;

// ------------------------------------------------------------
// Callback de GLFW: cuando cambias el tamaño de la ventana,
// OpenGL debe actualizar el viewport (zona de dibujo).
// ------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    (void)window;                 // evita warning de parámetro no usado
    glViewport(0, 0, width, height);
}

// ------------------------------------------------------------
// Entrada básica: pulsar ESC para cerrar
// ------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// ------------------------------------------------------------
// Configuración del “estado” de OpenGL (se hace una vez)
// ------------------------------------------------------------
void openGlInit()
{
    // Color de limpieza del color-buffer (fondo) -> gris oscuro
    glClearColor(0.08f, 0.08f, 0.08f, 1.0f);

    // Activamos z-buffer (depth test):
    // permite que fragmentos más cercanos oculten a los más lejanos.
    glEnable(GL_DEPTH_TEST);

    // Activamos transparencia (blending):
    // mezcla el color que dibujas con el color que ya hay en pantalla
    // según el alpha (canal A del vec4).
    glEnable(GL_BLEND);

    // Fórmula típica de transparencia:
    // colorFinal = alpha * colorNuevo + (1-alpha) * colorFondo
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Face culling (opcional):
    // Descarta caras “traseras” para ahorrar y evitar ver el interior.
    // En este ejercicio lo dejamos comentado para no perder caras por orientación.
    // glEnable(GL_CULL_FACE);
    // glCullFace(GL_BACK);
    // glFrontFace(GL_CCW);
}

// ------------------------------------------------------------
// Crea la geometría del cubo y la sube a la GPU.
//
// Este cubo está definido como 12 triángulos => 36 vértices.
// Solo guardamos posiciones (x,y,z) => 3 floats por vértice.
// ------------------------------------------------------------
void creaCubo()
{
    // Array en CPU con los vértices del cubo.
    // Cada cara del cubo se dibuja con 2 triángulos (6 vértices).
    // Hay 6 caras -> 6 * 6 = 36 vértices.
    float v[] = {
        // Cara +Z (frontal)
        -0.5f,-0.5f, 0.5f,   0.5f,-0.5f, 0.5f,   0.5f, 0.5f, 0.5f,
        -0.5f,-0.5f, 0.5f,   0.5f, 0.5f, 0.5f,  -0.5f, 0.5f, 0.5f,

        // Cara +X (derecha)
         0.5f,-0.5f, 0.5f,   0.5f,-0.5f,-0.5f,   0.5f, 0.5f,-0.5f,
         0.5f,-0.5f, 0.5f,   0.5f, 0.5f,-0.5f,   0.5f, 0.5f, 0.5f,

         // Cara -Z (trasera)
          0.5f,-0.5f,-0.5f,  -0.5f,-0.5f,-0.5f,  -0.5f, 0.5f,-0.5f,
          0.5f,-0.5f,-0.5f,  -0.5f, 0.5f,-0.5f,   0.5f, 0.5f,-0.5f,

          // Cara -X (izquierda)
          -0.5f,-0.5f,-0.5f,  -0.5f,-0.5f, 0.5f,  -0.5f, 0.5f, 0.5f,
          -0.5f,-0.5f,-0.5f,  -0.5f, 0.5f, 0.5f,  -0.5f, 0.5f,-0.5f,

          // Cara +Y (arriba)
          -0.5f, 0.5f, 0.5f,   0.5f, 0.5f, 0.5f,   0.5f, 0.5f,-0.5f,
          -0.5f, 0.5f, 0.5f,   0.5f, 0.5f,-0.5f,  -0.5f, 0.5f,-0.5f,

          // Cara -Y (abajo)
          -0.5f,-0.5f,-0.5f,   0.5f,-0.5f,-0.5f,   0.5f,-0.5f, 0.5f,
          -0.5f,-0.5f,-0.5f,   0.5f,-0.5f, 0.5f,  -0.5f,-0.5f, 0.5f,
    };

    // Generamos 1 VAO y 1 VBO (OpenGL devuelve IDs)
    glGenVertexArrays(1, &VAOCubo);
    glGenBuffers(1, &VBOCubo);

    // Activamos el VAO: todo lo que configuremos de atributos quedará guardado en él
    glBindVertexArray(VAOCubo);

    // Activamos el VBO como GL_ARRAY_BUFFER y subimos datos
    glBindBuffer(GL_ARRAY_BUFFER, VBOCubo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    // Definimos el atributo 0 del shader (layout(location=0)) = posición (vec3)
    // stride = 3*sizeof(float) porque SOLO hay posición por vértice
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Desactivamos VAO para no modificarlo accidentalmente
    glBindVertexArray(0);
}

int main()
{
    // ============================
    // 1) Inicialización GLFW
    // ============================
    glfwInit();

    // Pedimos OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Creamos ventana + contexto OpenGL
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
        "Cubo dos pases transparente",
        NULL, NULL);
    if (!window) return -1;

    // Activamos el contexto de esa ventana
    glfwMakeContextCurrent(window);

    // Registramos callback de resize
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // ============================
    // 2) Inicialización GLAD
    // ============================
    // GLAD carga los punteros a funciones OpenGL usando glfwGetProcAddress
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    // ============================
    // 3) Estado OpenGL + Shaders + Geometría
    // ============================
    openGlInit();

    // Compilar/linkar shaders (shader.vert / shader.frag)
    shaderProgram = setShaders("shader.vert", "shader.frag");

    // Crear el cubo (VAO/VBO)
    creaCubo();

    // ============================
    // 4) Bucle principal de render
    // ============================
    while (!glfwWindowShouldClose(window))
    {
        // 4.1) Procesar eventos e input
        glfwPollEvents();
        processInput(window);

        // 4.2) Limpiar buffers (color y profundidad)
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 4.3) Activar shaders
        glUseProgram(shaderProgram);

        // 4.4) Construir matrices para transformar el cubo
        //
        // model: transforma el cubo (rotación)
        // view: mueve la cámara (la alejamos en z para ver el cubo)
        // projection: perspectiva (fov/ratio/near/far)
        glm::mat4 model(1.0f);
        model = glm::rotate(model,
            (float)glfwGetTime() * 0.7f,
            glm::vec3(0, 1, 0));

        glm::mat4 view(1.0f);
        view = glm::translate(view, glm::vec3(0, 0, -2.2f));

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            (float)SCR_WIDTH / SCR_HEIGHT,
            0.1f,
            100.0f
        );

        // 4.5) Enviar matrices al shader (uniforms)
        // El shader debe tener: uniform mat4 model, view, projection
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"),
            1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"),
            1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"),
            1, GL_FALSE, glm::value_ptr(projection));

        // 4.6) Activar VAO del cubo
        glBindVertexArray(VAOCubo);

        // ============================================================
        // PASO 1: RELLENO TRANSPARENTE
        //
        // - glDepthMask(GL_FALSE):
        //   NO escribe en el z-buffer (pero sigue haciendo depth-test).
        //   Esto evita que el “sólido” deje el z-buffer “cerrado” para el pase 2.
        //
        // - glPolygonMode(GL_FILL):
        //   dibuja triángulos rellenos.
        //
        // - uColor = vec4(R,G,B,A) con A < 1:
        //   transparencia mediante blending.
        // ============================================================
        glDepthMask(GL_FALSE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        glUniform4f(glGetUniformLocation(shaderProgram, "uColor"),
            0.2f, 0.45f, 0.9f, 0.35f); // azul transparente

        glDrawArrays(GL_TRIANGLES, 0, 36);

        // ============================================================
        // PASO 2: LÍNEAS
        //
        // - glDepthMask(GL_TRUE): volvemos a permitir escritura en z-buffer
        // - glPolygonMode(GL_LINE): dibuja las aristas de los triángulos
        // - uColor alpha = 1: color sólido para las líneas
        //
        // NOTA:
        // Para ver SIEMPRE las líneas traseras:
        //   además deberías desactivar depth test aquí:
        //     glDisable(GL_DEPTH_TEST);
        // y/o desactivar culling en este pase.
        // ============================================================
        glDepthMask(GL_TRUE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        glUniform4f(glGetUniformLocation(shaderProgram, "uColor"),
            0.9f, 0.9f, 0.95f, 1.0f); // blanco sólido

        glDrawArrays(GL_TRIANGLES, 0, 36);

        // Desactivamos VAO
        glBindVertexArray(0);

        // 4.7) Mostrar frame (swap buffers)
        glfwSwapBuffers(window);
    }

    // ============================
    // 5) Limpieza (liberar recursos)
    // ============================
    glDeleteVertexArrays(1, &VAOCubo);
    glDeleteBuffers(1, &VBOCubo);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}