/******************************************
 * Generación de Ejes con Color usando Índices
 * Este programa crea una escena en OpenGL que dibuja los ejes X, Y y Z
 * con colores personalizados para cada uno, utilizando índices.
 ******************************************/

#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <bibliotecasCurso/lecturaShader_0_9.h>
#include <stdio.h>
#include <iostream>

 // Declaración de funciones
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
extern GLuint setShaders(const char* nVertx, const char* nFrag);

// Configuración de ventana
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Variables globales
GLuint shaderProgram;
unsigned int VAO;

/**
 * @brief Configura los vértices con color y los índices para dibujar los ejes.
 * Cada eje tiene un color distinto. Se usa VAO, VBO y EBO.
 */
void medianteIndicesColor() {
    unsigned int VBO, EBO;

    float vertices[] = {
        // Posición         // Color
        0.0f, 0.0f, 0.0f,   1.0f, 1.0f, 1.0f,  // Origen (blanco)
       
    };

    unsigned int indices[] = {
        0, 1, // Línea X
        0, 2, // Línea Y
        0, 3  // Línea Z
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Atributo de posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo de color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Liberar VBO y EBO (ya están vinculados al VAO)
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

/**
 * @brief Inicializa parámetros básicos de OpenGL como el z-buffer y el color*/
void openGlInit() {
    glClearDepth(1.0f);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

/**
 * @brief Función principal del programa. Inicializa GLFW, GLAD, shaders y ejecuta el bucle de renderizado.
 */
int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Clases", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Error al crear la ventana GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Error al inicializar GLAD" << std::endl;
        return -1;
    }

    openGlInit();
    shaderProgram = setShaders("shader.vert", "shader.frag");
    medianteIndicesColor();

    // Bucle principal
    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawElements(GL_LINES, 2, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Liberar recursos
    glDeleteVertexArrays(1, &VAO);
    glfwTerminate();
    return 0;
}

/**
 * @brief Procesa la entrada del teclado. Cierra la ventana si se presiona ESC.
 */
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}


/**
 * @brief Callback que ajusta el viewport cuando se cambia el tamaño de la ventana.
 */
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}
