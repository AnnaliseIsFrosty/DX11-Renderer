#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCREEN_WIDTH = 800;
const unsigned int SCREEN_HEIGHT = 600;

float vertices[2][12] = {
	{
		 0.25f,  0.25f, 0.0f,		// top right
		 0.25f, -0.75f, 0.0f,		// bottom right
		-0.75f, -0.75f, 0.0f,		// bottom left
		-0.75f,  0.25f, 0.0f		// top left 
	}, 
	{
		 0.75f,  0.75f, 0.0f,		// top right
		 0.75f, -0.25f, 0.0f,		// bottom right
		-0.25f, -0.25f, 0.0f,		// bottom left
		-0.25f,  0.75f, 0.0f		// top left 
	}
};
unsigned int indices[] = {  // note that we start from 0!
	0, 1, 3,				// first triangle
	1, 2, 3					// second triangle
};

// Vertex shader source code
const char* vertexShaderSource = "#version 330 core\n"
	"layout(location = 0) in vec3 aPos;\n"
	"void main() {\n"
	"	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
	"}\0";

const char* fragmentShaderSource0 = "#version 330 core\n"
	"out vec4 FragColor;\n"
	"void main() {\n"
	"	FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
	"}\0";

const char* fragmentShaderSource1 = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main() {\n"
"	FragColor = vec4(0.5f, 1.1f, 1.1f, 1.0f);\n"
"}\0";

int main() {
	// Configuring settings for the glfw window
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Renderer", NULL, NULL);
	
	if (window == NULL) {
		std::cout << "Failed to create window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// Glad : load all OpenGL function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

	
	// Vertex Shader
	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);
	
	// Compilation check
	int success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success); // checks if compilation was successful
	if (!success) {
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR : Vertex Shader compilation failed\n" << infoLog << std::endl;
	}

	// Fragment shader
	unsigned int fragmentShader0;
	fragmentShader0 = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader0, 1, &fragmentShaderSource0, NULL);
	glCompileShader(fragmentShader0);
	
	unsigned int fragmentShader1;
	fragmentShader1 = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader1, 1, &fragmentShaderSource1, NULL);
	glCompileShader(fragmentShader1);

	glGetShaderiv(fragmentShader0, GL_COMPILE_STATUS, &success); // checks if compilation was successful
	if (!success) {
		glGetShaderInfoLog(fragmentShader0, 512, NULL, infoLog);
		std::cout << "ERROR : Fragment Shader 0 compilation failed\n" << infoLog << std::endl;
	}

	// Shader program object links all the shaders together
	unsigned int shaderProgram[2];
	for (int i = 0; i < 2; i++) {
		shaderProgram[i] = glCreateProgram();
		glAttachShader(shaderProgram[i], vertexShader);
		(i == 0) ? glAttachShader(shaderProgram[i], fragmentShader0) : glAttachShader(shaderProgram[i], fragmentShader1);
		glLinkProgram(shaderProgram[i]);
	
		glGetProgramiv(shaderProgram[i], GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(shaderProgram[i], 512, NULL, infoLog);
			std::cout << "ERROR : Shader program linking failed\n" << infoLog << std::endl;
		}
		(i == 0) ? glDeleteShader(fragmentShader0) : glDeleteShader(fragmentShader1);
	}
	
	
	

	glDeleteShader(vertexShader);	// We delete the shaders because we don't need them
		//after linking them into the program object


	// Flowchart : Bind the vertex array object -> bind and set vertex buffers -> configure vertex attributes
	// Vertex array object
	unsigned int VAOs[2], VBOs[2], EBOs[2];
	for (int i = 0; i < 2; i++) {
		//unsigned int VAO;
		glGenVertexArrays(1, &VAOs[i]);
		glBindVertexArray(VAOs[i]);

		// Vertex buffer
		//unsigned int VBO;
		glGenBuffers(1, &VBOs[i]);
		glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[i]), vertices[i], GL_STATIC_DRAW);

		// Element buffer (for indices)
		//unsigned int EBOs[i];
		glGenBuffers(1, &EBOs[i]);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOs[i]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		// Tells the gpu how to process the vertex data from VRAM
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
		glEnableVertexAttribArray(0);

		// We can safely unbind VBO now that vertex attributes have been configured
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		// Supposedly we generally don't unbind VAOs and EBOs unless necessary so I won't do that
	}
	
	

	// Wireframe mode
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); 

	// Render loop
	while (!glfwWindowShouldClose(window)) {
		// input
		processInput(window);

		// Rendering
		glClearColor(0.3f, 0.7f, 1.f, 1.f);
		glClear(GL_COLOR_BUFFER_BIT);
		
		glUseProgram(shaderProgram[0]);
		glBindVertexArray(VAOs[0]);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glUseProgram(shaderProgram[1]);
		glBindVertexArray(VAOs[1]);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	for (int i = 0; i < 2; i++) {
		glDeleteVertexArrays(1, &VAOs[i]);
		glDeleteBuffers(1, &VBOs[i]);
		glDeleteBuffers(1, &EBOs[i]);
	}
	
	glDeleteProgram(shaderProgram[0]);
	glDeleteProgram(shaderProgram[1]);

	glfwTerminate();
	return 0;
}

void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}


// Callback for resizing the viewport
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}