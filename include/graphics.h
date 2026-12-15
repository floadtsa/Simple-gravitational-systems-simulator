#pragma once

#include <iostream>
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shaders.h"
#include "global.h"

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

GLuint CompileShader(GLenum type, const char* source);
GLuint CreateShaderProgram(const char* vshader, const char* fshader);
GLuint CreateComputeShaderProgram(const char* shader);
GLuint CreateTexture(const char* filename);

struct GraphicsHandler;
struct PointMassGraphics
{
	glm::vec2 vertices[4];
	unsigned int indices[6];
	float radius = 0.015;
	glm::vec3 color{0,0.6,0};
	GLuint VAO, VBO, EBO;

	PointMassGraphics();
	void SetColor(glm::vec3 col);
	void Update(glm::dvec2 position);
	void Render(GraphicsHandler& gh);
	void Trail(GraphicsHandler& gh);
};

struct ImageProcessor
{
	GLuint VAO, VBO, EBO;
	ImageProcessor();
	void Render(GraphicsHandler& gh, GLuint& texture);
	void Graph(GraphicsHandler& gh, GLuint texture, double energy, double time);
};

struct GraphicsHandler
{

	int simstate = 0;
	bool stop = false;
	GLFWwindow* window = nullptr;
	
	GLuint cs_texture;
	GLuint Egr_texture;//for energy error
	GLuint Mgr_texture;//for momentum error
	GLuint Agr_texture;//for angular momentum error
	GLuint Tgr_texture;//for trajectory error
	GLuint im_texLoc;
	GLuint im_shaderProgram;
	
	GLuint imtrail_shaderProgram;
	GLuint imtrail_scaleLoc;
	GLuint imtrail_positionLoc;
	GLuint imtrail_colorLoc;
	
	GLuint pm_shaderProgram;
	GLint pm_centerLoc;
	GLint pm_radiusLoc;
	GLint pm_colorLoc;

	int win_width, win_height;

	GraphicsHandler()
	{
		this->InitGraphics();
	}
	int InitGraphics()
	{
		glfwInit();
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		
		glfwWindowHint(GLFW_DEPTH_BITS, 24);
		window = glfwCreateWindow(WIDTH, HEIGHT, "SGSS", NULL, NULL);;

		if(!window){glfwTerminate();return 1;}

		glfwMakeContextCurrent(window);
		glfwSetWindowUserPointer(window, this);
		glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
		glfwSetKeyCallback(window, keyCallback);
	
		if(window == NULL || !gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){glfwTerminate();return 1;}
	
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
		imtrail_shaderProgram = CreateComputeShaderProgram(imCpShader);
		imtrail_scaleLoc = glGetUniformLocation(imtrail_shaderProgram, "scale");
		imtrail_positionLoc = glGetUniformLocation(imtrail_shaderProgram, "object_pos");
		imtrail_colorLoc = glGetUniformLocation(imtrail_shaderProgram, "point_color");
		
		im_shaderProgram = CreateShaderProgram(imVxShader, imFgShader);
		im_texLoc = glGetUniformLocation(im_shaderProgram, "tex");

		cs_texture = CreateTexture("textures/cs.png");
		Egr_texture = CreateTexture("textures/Egr.png");
		Mgr_texture = CreateTexture("textures/Mgr.png");
		Agr_texture = CreateTexture("textures/Agr.png");
		Tgr_texture = CreateTexture("textures/Tgr.png");

		pm_shaderProgram = CreateShaderProgram(pmVxShader, pmFgShader);
		pm_centerLoc = glGetUniformLocation(pm_shaderProgram, "center");
		pm_radiusLoc = glGetUniformLocation(pm_shaderProgram, "radius");
		pm_colorLoc = glGetUniformLocation(pm_shaderProgram, "color");
	
		return 0;
	}

};
