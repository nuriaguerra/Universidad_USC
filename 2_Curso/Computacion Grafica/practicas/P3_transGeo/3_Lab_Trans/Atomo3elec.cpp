

#include <glad/glad.h>
#include <glfw/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>
#include <stdio.h>
#include <math.h> 

#include <BibliotecasCurso/esfera.h>



//Para las transformaciones
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;


extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;



// unsigned int VBO, VAO, EBO;
unsigned int VAO;
unsigned int VAO_esfera;


void dibujaEjes() {
	unsigned int VBO, EBO;

	float vertices[] = {
		//Vertices          //Colores
		0.0f, 0.0f, 0.0f,	 0.0f, .0f, .0f,  // 0
		.5f, 0.0f, 0.0f,	 1.0f, .0f, .0f,  //x
		0.0f, .5f, 0.0f,	.0f, 1.0f, 0.0f, // y
		0.0f, .5f, 0.0f,	 .0f, .0f, 1.0f,  // z  
		.5f , .5f, 0.5f,	0.0f, .0f, .0f // 1,1,1 bueno realmente la mitad
	};
	unsigned int indices[] = {  // empieza desde cero
		0, 1,
		0, 2,
		0, 3,
		0, 4
	};

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	// bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// position Color

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);



	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);

}


#define GL_PI 3.14f
#define RADIO .5
void dibuja_esfera() {
	unsigned int VBO;
	//set up vertex data (and buffer(s)) and configure vertex attributes

	glGenVertexArrays(1, &VAO_esfera);
	glGenBuffers(1, &VBO);


	glBindVertexArray(VAO_esfera);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);



	// Normales
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);

	// texture 
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(2);

	// vertices
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
	glEnableVertexAttribArray(0);


	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);

}


void openGlInit() {
	//Habilito aqui el depth en vez de arriba para los usuarios de linux y mac mejor arriba
	//Incializaciones varias
	glClearDepth(1.0f); //Valor z-buffer
	glClearColor(.0f, .0f, .0f, 1.0f);  // valor limpieza buffer color
	glEnable(GL_DEPTH_TEST); // z-buffer
	glEnable(GL_CULL_FACE); //ocultacion caras back
	glCullFace(GL_BACK);
}

float fAngulo = 0;

double lastTime = 0;
void Display();
void Idle(GLFWwindow* window) {
	double currentTime = glfwGetTime();
	double deltaTime = currentTime - lastTime;
	lastTime = currentTime;
	// Incremento del ángulo en función del tiempo real
	fAngulo += (float)(deltaTime * 5.0f); // velocidad ajustable
	if (fAngulo > 360.0f) fAngulo -= 360.0f;
	Display();
}


void Display() {
	// render
		// ------
	glClearColor(.0f, .0f, .0f, 1.0f); //Borro el Buffer the la ventana
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);



	//Scala gira  y rota sobre si mismo.
	glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);


	glm::mat4 Mmodel; // es la matriz de transformacion		
	unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");//la busco en el shader

	// create transformations
		//Ejes
	Mmodel = glm::mat4();// matriz identidad
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
	glBindVertexArray(VAO); // el dibujo
	glDrawElements(GL_LINES, 8, GL_UNSIGNED_INT, 0);

	//Nucleo
	//Calculo la Matriz 
	Mmodel = glm::mat4(1.0); // identity matrix

	Mmodel = glm::scale(Mmodel, glm::vec3(.075, .075, .075));

	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));//La mapeo

	glBindVertexArray(VAO_esfera);
	glDrawArrays(GL_TRIANGLES, 0, 1080);


	//Electron
	//Calculo la Matriz 
	Mmodel = glm::mat4(); // identity matrix

	// Lo giro en funcion del tiempo
	Mmodel = glm::rotate(Mmodel, (float)fAngulo, glm::vec3(0.0f, 1.0f, 0.0f));
	Mmodel = glm::translate(Mmodel, glm::vec3(0.25f, 0.0f, 0.0f));
	Mmodel = glm::scale(Mmodel, glm::vec3(.05, .05, .05));

	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel)); //La mapeo
	glBindVertexArray(VAO_esfera);
	glDrawArrays(GL_TRIANGLES, 0, 1080);


	//Electron-II
	//Calculo la Matriz 
	Mmodel = glm::mat4(); // identity matrix

	// Lo giro en funcion del tiempo
	Mmodel = glm::rotate(Mmodel, (float)35.0, glm::vec3(.0f, .0f, 1.0f));
	Mmodel = glm::rotate(Mmodel, (float)fAngulo + 45.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	Mmodel = glm::translate(Mmodel, glm::vec3(0.45f, 0.0f, 0.0f));
	Mmodel = glm::scale(Mmodel, glm::vec3(.05, .05, .05));

	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel)); //La mapeo
	glBindVertexArray(VAO_esfera);
	glDrawArrays(GL_TRIANGLES, 0, 1080);

	//Electron-III
	//Calculo la Matriz 
	Mmodel = glm::mat4(); // identity matrix

	// Lo giro en funcion del tiempo
	Mmodel = glm::rotate(Mmodel, (float)(-35.0f), glm::vec3(.0f, .0f, 1.0f));
	Mmodel = glm::rotate(Mmodel, (float)fAngulo - 45.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	Mmodel = glm::translate(Mmodel, glm::vec3(0.65f, 0.0f, 0.0f));
	Mmodel = glm::scale(Mmodel, glm::vec3(.05, .05, .05));
	//La cargo
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glBindVertexArray(VAO_esfera);
	glDrawArrays(GL_TRIANGLES, 0, 1080);


	glBindVertexArray(0); // unbind 


}



int main()
{
	// glfw: initialize and configure
	// ------------------------------
// Inicialización de GLFW
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	//Creo la ventana

// Creación de la ventana principal
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Rotatrans", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Fallo Crear Ventana" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// glad: 
	// ---------------------------------------
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}


	openGlInit();

	shaderProgram = setShaders("electron.vert", "electron.frag");

	dibujaEjes();
	dibuja_esfera();


	// Activamos el shader program
	glUseProgram(shaderProgram); // lo muevo para aqui por no 
	// -----------
	while (!glfwWindowShouldClose(window))
	{
		// input
		// -----
		processInput(window);
		Idle(window);

		// glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
	// -------------------------------------------------------------------------------
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	// optional: de-allocate all resources once they've outlived their purpose:
	// ------------------------------------------------------------------------
	glDeleteVertexArrays(1, &VAO);


	// glfw: terminate, clearing all previously allocated GLFW resources.
	// ------------------------------------------------------------------
	glfwTerminate();
	return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	// make sure the viewport matches the new window dimensions; note that width and 
	// height will be significantly larger than specified on retina displays.
	glViewport(0, 0, width, height);
}
