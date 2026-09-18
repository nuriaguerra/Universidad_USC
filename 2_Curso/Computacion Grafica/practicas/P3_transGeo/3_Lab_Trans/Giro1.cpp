#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <stdio.h>
#include <math.h> 
#include <bibliotecasCurso/lecturaShader_0_9.h>

//Para las transformaciones
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 640;

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

unsigned int VAO;
unsigned int VAOCuadrado;

void dibujaEjes() {
    unsigned int VBO;

    // Vértices para ejes SIN INDEXAR - cada línea tiene 2 vértices completos
    float vertices[] = {
        // Eje X (rojo) - línea completa
        // Posición          // Color
        0.0f, 0.0f, 0.0f,    0.0f, 0.0f, 0.0f,  // Inicio eje X
        0.5f, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f,  // Fin eje X

        // Eje Y (verde) - línea completa
        0.0f, 0.0f, 0.0f,    0.0f, 0.0f, 0.0f,  // Inicio eje Y
        0.0f, 0.5f, 0.0f,    0.0f, 1.0f, 0.0f,  // Fin eje Y

        // Eje Z (azul) - línea completa
        0.0f, 0.0f, 0.0f,    0.0f, 0.0f, 0.0f,  // Inicio eje Z
        0.0f, 0.0f, 0.5f,    0.0f, 0.0f, 1.0f,  // Fin eje Z

        // Línea al punto (0.5,0.5,0.5) - línea completa
        0.0f, 0.0f, 0.0f,    0.0f, 0.0f, 0.0f,  // Origen
        0.5f, 0.5f, 0.5f,    0.0f, 0.0f, 0.0f   // Punto (0.5,0.5,0.5)
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // NOTA: No eliminamos VBO aquí, se elimina al final del programa
}

void dibujaCuadrado() {
    unsigned int VBO;

    float vertices[] = {
        // Triángulo 1 - frontal
        // Posición           // Color
        -1.0f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,  // esquina inferior izquierda (azul)
         1.0f, -1.0f,  0.0f,  1.0f, 0.0f, 1.0f,  // esquina inferior derecha (magenta)
         1.0f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f,  // esquina superior derecha (cian)

         // Triángulo 2 - frontal (sin duplicados)
          1.0f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f,  // esquina superior derecha (cian)
         -1.0f,  1.0f,  0.0f,  0.0f, 0.0f, 0.0f,  // esquina superior izquierda (negro)
         -1.0f, -1.0f,  0.0f,  1.0f, 1.0f, 0.0f   // esquina inferior izquierda (amarillo)
    };

    glGenVertexArrays(1, &VAOCuadrado);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAOCuadrado);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // vertices
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // colores
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void openGlInit() {
    glClearDepth(1.0f); // Valor z-buffer
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);  // valor limpieza buffer color
    glEnable(GL_DEPTH_TEST); // z-buffer
    glEnable(GL_CULL_FACE); // ocultacion caras back
    glCullFace(GL_BACK);
}

int main()
{
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear ventana
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Rotatrans", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Fallo Crear Ventana" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    openGlInit();

    shaderProgram = setShaders("Giro1.vert", "Giro1.frag");
    dibujaCuadrado();
    dibujaEjes();

    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Para dibujarlos en lineas
    glUseProgram(shaderProgram);

    // Lazo principal
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        // render
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // ============ VIEWPORT IZQUIERDO ============
        glViewport(0, 0, SCR_WIDTH / 2, SCR_HEIGHT);

        glm::mat4 transform;
        unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");

        // Ejes - viewport izquierdo
        transform = glm::mat4(1.0f); // matriz identidad
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
        glBindVertexArray(VAO);
        glDrawArrays(GL_LINES, 0, 8); // 8 vértices = 4 líneas × 2 vértices por línea

        // Cuadrado - viewport izquierdo (escala → traslación → rotación)
        transform = glm::mat4(1.0f);
        transform = glm::translate(transform, glm::vec3(0.25f, 0.0f, 0.0f));
        transform = glm::rotate(transform, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));
        transform = glm::scale(transform, glm::vec3(0.1f, 0.1f, 0.1f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
        glBindVertexArray(VAOCuadrado);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // ============ VIEWPORT DERECHO ============
        glViewport(SCR_WIDTH / 2, 0, SCR_WIDTH / 2, SCR_HEIGHT);

       //.........................................//






        //......................................//
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Limpieza
    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &VAOCuadrado);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
