#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <iostream>
#include <BibliotecasCurso/lecturaShader_0_9.h>

// Librerias matematicas
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// ─────────────────────────────────────────────
// SHADER DEL PROFE
// ─────────────────────────────────────────────
extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

// ─────────────────────────────────────────────
// GLOBALS
// ─────────────────────────────────────────────
const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 400;

unsigned int VAO;                        // ejes
unsigned int VAOCuadrado, VBOCuadrado;   // cubo

// ─────────────────────────────────────────────
// INPUT
// ─────────────────────────────────────────────
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// ─────────────────────────────────────────────
// GEOMETRÍA
// ─────────────────────────────────────────────
void dibujaEjes() {
    unsigned int VBO;
    float vertices[] = {
        // Posición            Color
         0.0f, 0.0f, 0.0f,   1.0f, 0.0f, 0.0f,  // eje X
         1.0f, 0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
         0.0f, 0.0f, 0.0f,   0.0f, 1.0f, 0.0f,  // eje Y
         0.0f, 1.0f, 0.0f,   0.0f, 1.0f, 0.0f,
         0.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,  // eje Z
         0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 1.0f,
         0.0f, 0.0f, 0.0f,   1.0f, 1.0f, 1.0f,  // diagonal
         0.5f, 0.5f, 0.5f,   1.0f, 1.0f, 1.0f,
    };
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void dibujaCubo() {
    unsigned int VBO;
    float vertices[] = {
        // Cara frontal (rojo)
        -0.5f,-0.5f, 0.5f,  1,0,0,   0.5f,-0.5f, 0.5f,  1,0,0,   0.5f, 0.5f, 0.5f,  1,0,0,
        -0.5f,-0.5f, 0.5f,  1,0,0,   0.5f, 0.5f, 0.5f,  1,0,0,  -0.5f, 0.5f, 0.5f,  1,0,0,
        // Cara trasera (verde)
        -0.5f,-0.5f,-0.5f,  0,1,0,   0.5f, 0.5f,-0.5f,  0,1,0,   0.5f,-0.5f,-0.5f,  0,1,0,
        -0.5f,-0.5f,-0.5f,  0,1,0,  -0.5f, 0.5f,-0.5f,  0,1,0,   0.5f, 0.5f,-0.5f,  0,1,0,
        // Cara izquierda (azul)
        -0.5f,-0.5f,-0.5f,  0,0,1,  -0.5f,-0.5f, 0.5f,  0,0,1,  -0.5f, 0.5f, 0.5f,  0,0,1,
        -0.5f,-0.5f,-0.5f,  0,0,1,  -0.5f, 0.5f, 0.5f,  0,0,1,  -0.5f, 0.5f,-0.5f,  0,0,1,
        // Cara derecha (amarillo)
         0.5f,-0.5f,-0.5f,  1,1,0,   0.5f, 0.5f, 0.5f,  1,1,0,   0.5f,-0.5f, 0.5f,  1,1,0,
         0.5f,-0.5f,-0.5f,  1,1,0,   0.5f, 0.5f,-0.5f,  1,1,0,   0.5f, 0.5f, 0.5f,  1,1,0,
         // Cara superior (magenta)
         -0.5f, 0.5f,-0.5f,  1,0,1,  -0.5f, 0.5f, 0.5f,  1,0,1,   0.5f, 0.5f, 0.5f,  1,0,1,
         -0.5f, 0.5f,-0.5f,  1,0,1,   0.5f, 0.5f, 0.5f,  1,0,1,   0.5f, 0.5f,-0.5f,  1,0,1,
         // Cara inferior (cyan)
         -0.5f,-0.5f,-0.5f,  0,1,1,   0.5f,-0.5f, 0.5f,  0,1,1,  -0.5f,-0.5f, 0.5f,  0,1,1,
         -0.5f,-0.5f,-0.5f,  0,1,1,   0.5f,-0.5f,-0.5f,  0,1,1,   0.5f,-0.5f, 0.5f,  0,1,1,
    };
    glGenVertexArrays(1, &VAOCuadrado);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOCuadrado);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void openGlInit() {
    glClearDepth(1.0f);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

// ─────────────────────────────────────────────
// RENDER — 3 viewports
// ─────────────────────────────────────────────
void render(GLFWwindow* window) {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgram);
    unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
    float t = (float)glfwGetTime();
    int W = SCR_WIDTH / 3;
    int H = SCR_HEIGHT;
    glm::mat4 model;

    // ── VP1 ── Gira sobre sí mismo (traslación → rotación → escala)
    glViewport(0, 0, W, H);

    model = glm::mat4(1.0f);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 8);

    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.4f, 0.0f, 0.0f));
    model = glm::rotate(model, t, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(0.15f, 0.15f, 0.15f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(VAOCuadrado);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // ── VP2 ── Gira alrededor del origen (rotación → traslación → escala)
    glViewport(W, 0, W, H);

    model = glm::mat4(1.0f);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 8);

    model = glm::mat4(1.0f);
    model = glm::rotate(model, t, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::translate(model, glm::vec3(0.4f, 0.0f, 0.0f));
    model = glm::scale(model, glm::vec3(0.15f, 0.15f, 0.15f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(VAOCuadrado);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // ── VP3 ── Giro combinado (órbita + autorotación)
    glViewport(W * 2, 0, W, H);

    model = glm::mat4(1.0f);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 8);

    model = glm::mat4(1.0f);
    model = glm::rotate(model, t, glm::vec3(0.0f, 1.0f, 0.0f)); // órbita
    model = glm::translate(model, glm::vec3(0.4f, 0.0f, 0.0f));
    model = glm::rotate(model, t * 3.0f, glm::vec3(0.0f, 1.0f, 0.0f)); // autorotación
    model = glm::scale(model, glm::vec3(0.15f, 0.15f, 0.15f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(VAOCuadrado);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glfwSwapBuffers(window);
}

// ─────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────
int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
        "Ejercicio 1 - Gira/Rota", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    openGlInit();
    shaderProgram = setShaders("shader.vert", "shader.frag");
    dibujaEjes();
    dibujaCubo();

    while (!glfwWindowShouldClose(window)) {
        processInput(window);
        render(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &VAOCuadrado);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}