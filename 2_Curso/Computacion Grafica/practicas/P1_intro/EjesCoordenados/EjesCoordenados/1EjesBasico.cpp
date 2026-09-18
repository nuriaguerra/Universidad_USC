/***********************************/
/*Main para construir unos ejes basicos*/
/**************************************/


#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>

// Tamaño de la ventana
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Variables globales por comodidad
int shaderProgram;
unsigned int VAO, VBO, EBO;

// Función para gestionar la entrada del teclado
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// Función para inicializar OpenGL
void openGlInit()
{
    glClearDepth(1.0f);                      // Valor inicial del z-buffer
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);    // Color de limpieza del buffer, glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);                // Activar z-buffer
    glEnable(GL_CULL_FACE);                 // Ocultar caras traseras
    glCullFace(GL_BACK);
}

// Función para configurar los datos de vértices
void medianteArray()
{
    float vertices[] = {
        // Eje X
        0.0f, 0.0f, 0.0f, //punto origen
        0.5f, 0.0f, 0.0f, //punto final en el eje X
        // Eje Y
       0.0f, 0.0f, 0.0f,
       0.0f, 0.5f, 0.0f,
        // Eje Z
       0.0f, 0.0f, 0.0f,
       0.5f, 0.5f, 0.0f,
      
    };

    // Generar y vincular VAO
    glGenVertexArrays(1, &VAO); //genera indices unicos y los almacena en un array (para garantizar que no están siendo usados)
    glBindVertexArray(VAO); //cualquier operacion que se vaya a hacer sobre el, se realiza sobre el VAO

    // Generar y vincular VBO
    glGenBuffers(1, &VBO); //se genera un vértica buffer object
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); //indica que es un array, el tamaño, el nombre del array y que sea static para que no se borre

    // Configurar atributos de vértice
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0); //como estan organizados los punteros, layout, numero de elementos, tamaño...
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
    openGlInit(); //funcion generica 

    // Cargar shaders
    shaderProgram = setShaders("ejes.vert", "ejes.frag"); //van siempre en pareja, siempre vert con frag, agrupados en un mismo indice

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
        glClearColor(1.2f, 1.3f, 1.3f, 1.0f); //glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Dibujar ejes
        glUseProgram(shaderProgram); //cuando se dibuja algo, cada objeto con un shader diferente
        glBindVertexArray(VAO); //operaciones que se hacen sobra VAO se realiza sobre este
        glDrawArrays(GL_LINES, 0, 6); //lo que se va a dibujar del array, lineas, comienza en 0 y ensambla 2 vertices (solo X) o 4 (X e Y)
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
