#/******************************************
 * Generación de Ejes básicos indexados
 * Este programa crea una escena simple en OpenGL
 * que dibuja los ejes X, Y y Z usando índices.
 ******************************************/

#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <iostream>
#include <BibliotecasCurso/lecturaShader_0_9.h>


 // Declaración de funciones externas
GLuint setShaders(const char* nVertx, const char* nFrag);
void processInput(GLFWwindow* window);

// Configuración de ventana
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Variables globales para comodidad
int shaderProgram;
unsigned int VAO, VBO, EBO;

/**
 * @brief Configura los datos de vértices e índices para representar los ejes X, Y y Z.
 * Utiliza un VAO, VBO y EBO para almacenar la geometría y los índices.
 */
void medianteIndices() {
    float vertices[] = {
        0.0f, 0.0f, 0.0f, // origen
        0.5f, 0.0f, 0.0f, // eje X
       
    };

    unsigned int indices[] = {
        0, 1, // línea X
     
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0); // Desvincular VAO
}

/**
 * @brief Inicializa parámetros básicos de OpenGL como el z-buffer y el color de fondo.
 */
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

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Error al crear la ventana GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Error al inicializar GLAD" << std::endl;
        return -1;
    }

    shaderProgram = setShaders("ejes.vert", "ejes.frag");

    openGlInit();
    medianteIndices();

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Dibujar en modo línea

    // Bucle principal de renderizado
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
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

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

