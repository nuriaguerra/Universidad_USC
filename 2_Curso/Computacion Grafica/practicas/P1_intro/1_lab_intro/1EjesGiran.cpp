/***********************************/
/*Main para construir unos ejes basicos*/
/**************************************/


#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>

// Librerias matematicas
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
// Tamaño de la ventana
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Variables globales por comodidad
int shaderProgram;
unsigned int VAO, VBO, EBO;

// ... (variables giro) ...
float rotationX = 0.0f;
float rotationY = 0.0f;

// Función para gestionar la entrada del teclado
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = 0.01f; // Sensibilidad del giro
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    rotationX -= speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  rotationX += speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  rotationY -= speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY += speed;
}
// Función para inicializar OpenGL
void openGlInit()
{
    glClearDepth(1.0f);                      // Valor inicial del z-buffer
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);    // Color de limpieza del buffer
    glEnable(GL_DEPTH_TEST);                // Activar z-buffer
    glEnable(GL_CULL_FACE);                 // Ocultar caras traseras
    glCullFace(GL_BACK);
}

// Función para configurar los datos de vértices
void medianteArray()
{
    float vertices[] = {
        // Eje X
        0.0f, 0.0f, 0.0f,
        0.5f, 0.0f, 0.0f,
        // Eje Y
        0.0f, 0.0f, 0.0f,
        0.0f, 0.5f, 0.0f,
        // Eje Z
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.5f
    };

    // Generar y vincular VAO
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    // Generar y vincular VBO
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Configurar atributos de vértice
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Desvincular VBO y VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Función para compilar y vincular shaders (debes implementarla)
GLuint setShaders(const char* nVertx, const char* nFrag);

int main()
{
    // Inicializar GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear ventana
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Dibujo de Ejes", nullptr, nullptr);
    if (window == nullptr)
    {
        printf("Error al crear la ventana GLFW");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Inicializar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Fallo en la inicialización de GLAD");
        return -1;
    }

    // Inicializar OpenGL
    openGlInit();

    // Cargar shaders
    shaderProgram = setShaders("ejesGiran.vert", "ejesGiran.frag");

    // Configurar datos de vértices
    medianteArray();

    // Dibujar en modo línea
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // Bucle principal
    while (!glfwWindowShouldClose(window))
    {
        // Procesar entrada
        processInput(window);

        // Limpiar buffers
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Dibujar ejes
        glUseProgram(shaderProgram);

        // 1. Crear la matriz de transformación
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, rotationX, glm::vec3(1.0f, 0.0f, 0.0f)); // Rotar en X
        model = glm::rotate(model, rotationY, glm::vec3(0.0f, 1.0f, 0.0f)); // Rotar en Y

        // 2. Enviar la matriz al shader
        unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glBindVertexArray(VAO);
        glDrawArrays(GL_LINES, 0, 6);
        glBindVertexArray(0);

        // Intercambiar buffers y procesar eventos
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Liberar recursos
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    // Finalizar GLFW
    glfwTerminate();
    return 0;
}
