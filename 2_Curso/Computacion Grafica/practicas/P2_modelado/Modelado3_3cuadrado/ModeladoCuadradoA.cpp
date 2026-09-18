#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <iostream>
#include <BibliotecasCurso/lecturaShader_0_9.h>

// Librerias matematicas
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void processInput(GLFWwindow* window);

// Configuración de la ventana
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

// Declaración externa de función para cargar shaders
extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

// Vertex Array Objects para los ejes y el cuadrado
unsigned int VAO;
unsigned int VAOCuadrado, VBOCuadrado;

// Variables de giro
float rotationX = 0.0f;
float rotationY = 0.0f;

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = 0.001f;

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    rotationX -= speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  rotationX += speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  rotationY -= speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY += speed;
}


void dibujaEjes() {
    unsigned int VBO;

    // Vértices para las líneas de los ejes (sin indices)
    // Cada línea necesita 2 vértices (inicio y fin)
    float vertices[] = {
        // Eje X (rojo)
        // Posición          // Color
        0.0f, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f,  // Inicio eje X
        0.5f, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f,  // Fin eje X

        // Eje Y (verde)
        0.0f, 0.0f, 0.0f,    0.0f, 1.0f, 0.0f,  // Inicio eje Y
        0.0f, 0.5f, 0.0f,    0.0f, 1.0f, 0.0f,  // Fin eje Y

        // Eje Z (azul)
        0.0f, 0.0f, 0.0f,    0.0f, 0.0f, 1.0f,  // Inicio eje Z
        0.0f, 0.0f, 0.5f,    0.0f, 0.0f, 1.0f,  // Fin eje Z

        // Línea al punto (0.5,0.5,0.5) (blanco)
        0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,  // Origen
        0.5f, 0.5f, 0.5f,    1.0f, 1.0f, 1.0f   // Punto (0.5,0.5,0.5)
    };

    // Generar y configurar buffers
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    // Configurar VBO con datos de vértices
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Atributo 0: Posición (3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo 1: Color (3 floats)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Limpiar binding
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // NOTA: No eliminamos VBO aquí, lo hacemos en la limpieza final
}

void dibujaCubo() {
    unsigned int VBO;

    //dibujaCuadrado
    // Vértices para un cuadrado en el plano Z=0.5 (sin vértices duplicados)
    //float vertices[] = {
        // Triángulo 1
     //   -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  // esquina inferior izquierda (rojo)
     //    0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  // esquina inferior derecha (verde)
     //    0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  // esquina superior derecha (azul)

    //};

    float vertices[] = {

        // ===== Cara frontal (Z positivo) =====
        -0.5f, -0.5f,  0.5f,   1,0,0,
         0.5f, -0.5f,  0.5f,   1,0,0,
         0.5f,  0.5f,  0.5f,   1,0,0,

        -0.5f, -0.5f,  0.5f,   1,0,0,
         0.5f,  0.5f,  0.5f,   1,0,0,
        -0.5f,  0.5f,  0.5f,   1,0,0,


        // ===== Cara trasera (Z negativo) =====
        -0.5f, -0.5f, -0.5f,   0,1,0,
         0.5f,  0.5f, -0.5f,   0,1,0,
         0.5f, -0.5f, -0.5f,   0,1,0,

        -0.5f, -0.5f, -0.5f,   0,1,0,
        -0.5f,  0.5f, -0.5f,   0,1,0,
         0.5f,  0.5f, -0.5f,   0,1,0,


         // ===== Cara izquierda =====
         -0.5f, -0.5f, -0.5f,   0,0,1,
         -0.5f, -0.5f,  0.5f,   0,0,1,
         -0.5f,  0.5f,  0.5f,   0,0,1,

         -0.5f, -0.5f, -0.5f,   0,0,1,
         -0.5f,  0.5f,  0.5f,   0,0,1,
         -0.5f,  0.5f, -0.5f,   0,0,1,


         // ===== Cara derecha =====
          0.5f, -0.5f, -0.5f,   1,1,0,
          0.5f,  0.5f,  0.5f,   1,1,0,
          0.5f, -0.5f,  0.5f,   1,1,0,

          0.5f, -0.5f, -0.5f,   1,1,0,
          0.5f,  0.5f, -0.5f,   1,1,0,
          0.5f,  0.5f,  0.5f,   1,1,0,


          // ===== Cara superior =====
          -0.5f,  0.5f, -0.5f,   1,0,1,
          -0.5f,  0.5f,  0.5f,   1,0,1,
           0.5f,  0.5f,  0.5f,   1,0,1,

          -0.5f,  0.5f, -0.5f,   1,0,1,
           0.5f,  0.5f,  0.5f,   1,0,1,
           0.5f,  0.5f, -0.5f,   1,0,1,


           // ===== Cara inferior =====
           -0.5f, -0.5f, -0.5f,   0,1,1,
            0.5f, -0.5f,  0.5f,   0,1,1,
           -0.5f, -0.5f,  0.5f,   0,1,1,

           -0.5f, -0.5f, -0.5f,   0,1,1,
            0.5f, -0.5f, -0.5f,   0,1,1,
            0.5f, -0.5f,  0.5f,   0,1,1,
    };


    glGenVertexArrays(1, &VAOCuadrado);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAOCuadrado);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Configurar atributos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void openGlInit() {
    // Configuración inicial de OpenGL
    glClearDepth(1.0f);              // Valor inicial del z-buffer
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);  // Color de limpieza (negro)
    glEnable(GL_DEPTH_TEST);         // Habilitar test de profundidad
    glEnable(GL_CULL_FACE);          // Ocultar caras traseras
    glCullFace(GL_BACK);             // Especificar que caras ocultar
    glFrontFace(GL_CCW);
}

int main()
{
    // Inicializar GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear ventana
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Clases", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Cargar funciones de OpenGL con GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    openGlInit();  // Configuración OpenGL

    // Cargar shaders
    shaderProgram = setShaders("shader.vert", "shader.frag");

    // Crear geometría
    dibujaEjes();
    dibujaCubo();

    // Loop principal
    while (!glfwWindowShouldClose(window)) {
        // Input
        processInput(window);

        // Render
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);  // Color turquesa
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Usar el programa de shaders
        glUseProgram(shaderProgram);

        // 1. Crear la matriz de transformación
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, rotationX, glm::vec3(1.0f, 0.0f, 0.0f)); // Rotar en X
        model = glm::rotate(model, rotationY, glm::vec3(0.0f, 1.0f, 0.0f)); // Rotar en Y

         // 2. Enviar la matriz al shader
        unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        // Dibujar cuadrado en modo línea
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); //cambiamos GL_LINE por GL_FILL
        glBindVertexArray(VAOCuadrado);
        //glDrawArrays(GL_TRIANGLES, 0, 3);  // 3 vértices para 1 triángulos
        //glDrawArrays(GL_TRIANGLES, 0, 36);

        // RELLENO
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // LÍNEAS encima
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // Dibujar ejes en modo sólido (líneas)
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glBindVertexArray(VAO);
        glDrawArrays(GL_LINES, 0, 8);  // 8 vértices para 4 líneas

        glBindVertexArray(0);

        // Intercambiar buffers y procesar eventos
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Limpieza
    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &VAOCuadrado);
    glDeleteBuffers(1, &VBOCuadrado);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

//Funcion definida arriba por el giro de los ejes
//void processInput(GLFWwindow* window) {
//    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
//        glfwSetWindowShouldClose(window, true);
//}