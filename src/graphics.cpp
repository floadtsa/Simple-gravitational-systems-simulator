#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "graphics.h"

PointMassGraphics::PointMassGraphics()
	: VAO(0), VBO(0), EBO(0)
{
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(glm::vec2), nullptr, GL_DYNAMIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), nullptr, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(glm::vec2), (void*)0);
	glEnableVertexAttribArray(0);

	indices[0] = 0;
	indices[1] = 1;
	indices[2] = 2;
	indices[3] = 1;
	indices[4] = 2;
	indices[5] = 3;

	glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, 6 * sizeof(unsigned int), indices);
}
void PointMassGraphics::SetColor(glm::vec3 col){color = col;}

ImageProcessor::ImageProcessor()
	: VAO(0), VBO(0), EBO(0)
{
	float vertices[] = 
	{
		// x,    y,     u,    v
		-1.0f, -1.0f,  0.0f, 0.0f,
     	1.0f, -1.0f,  1.0f, 0.0f,
		1.0f,  1.0f,  1.0f, 1.0f,
		-1.0f,  1.0f,  0.0f, 1.0f
	};

	unsigned int indices[] = 
	{
		0, 1, 2,
		2, 3, 0
	};

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 4 * 16, vertices, GL_STATIC_DRAW);
	//because float x,y,u,v = 16 bytes	

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, (void*)8);
	glEnableVertexAttribArray(1);

}

void ImageProcessor::Render(GraphicsHandler& gh, GLuint& texture)
{
	glUseProgram(gh.im_shaderProgram);

	glUniform1i(gh.im_texLoc, 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}
void ImageProcessor::Graph(GraphicsHandler& gh, GLuint texture, double energy, double time)
{
	glUseProgram(gh.imtrail_shaderProgram);
	glUniform1f(gh.imtrail_scaleLoc, 2);
	glUniform2f(gh.imtrail_positionLoc, 1000/(LENGTH_OF_THE_GRAPHS/time), energy + 0.5*HEIGHT);
	glUniform4f(gh.imtrail_colorLoc, 0,0.6,0, 1);
	glBindImageTexture(0, texture, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA8);
	glDispatchCompute((WIDTH + 15) / 16,(HEIGHT + 15) / 16,1);
}

void PointMassGraphics::Update(glm::dvec2 position)
{
	glBindVertexArray(VAO);

	float px, py;

	px = position.x * (double(WIDTH) / double(WORLD_SIZE_X));
	py = position.y * (double(HEIGHT) / double(WORLD_SIZE_Y));

	vertices[0] = glm::vec2(px-radius, py+radius);
	vertices[1] = glm::vec2(px+radius, py+radius);
	vertices[2] = glm::vec2(px-radius, py-radius);
	vertices[3] = glm::vec2(px+radius, py-radius);
	
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, 4 * sizeof(glm::vec2), vertices);

	glBindVertexArray(0);
}
void PointMassGraphics::Render(GraphicsHandler& gh)
{
	glUseProgram(gh.pm_shaderProgram);
	glUniform2f(gh.pm_centerLoc,((vertices[0].x + radius + 1)/2)*gh.win_height, ((vertices[0].y - radius + 1)/2)*gh.win_height);
	glUniform1f(gh.pm_radiusLoc, radius*gh.win_height/2);
	glUniform4f(gh.pm_colorLoc, color.x,color.y,color.z, 1);
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}
void PointMassGraphics::Trail(GraphicsHandler& gh)
{
	glUseProgram(gh.imtrail_shaderProgram);
	glUniform1f(gh.imtrail_scaleLoc, 0.5);
	glUniform2f(gh.imtrail_positionLoc, ((vertices[0].x + radius + 1)/2)*WIDTH, ((vertices[0].y - radius + 1)/2)*HEIGHT);
	glUniform4f(gh.imtrail_colorLoc, color.x/1.5,color.y/1.5,color.z/1.5, 1);
	glBindImageTexture(0, gh.cs_texture, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA8);
	glDispatchCompute((WIDTH + 15) / 16,(HEIGHT + 15) / 16,1);	
	//glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT);
}
GLuint CompileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    
        if (!success)
        {
            char infoLog[1024];
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            std::cout << "\033[31m" << "Shader compile error:\n" << "\033[0m" << infoLog << std::endl;
        }
    return shader;
}
GLuint CreateComputeShaderProgram(const char* shader)
{
	GLuint compute = CompileShader(GL_COMPUTE_SHADER, shader);
	GLuint program = glCreateProgram();
	glAttachShader(program, compute);
	glLinkProgram(program);
	glDeleteShader(compute);
	return program;
}
GLuint CreateShaderProgram(const char* vshader, const char* fshader) 
{
    GLuint vertex = CompileShader(GL_VERTEX_SHADER, vshader);
    GLuint fragment = CompileShader(GL_FRAGMENT_SHADER, fshader);

    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}
GLuint CreateTexture(const char* filename)
{
    GLuint texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); 

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(filename, &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    stbi_image_free(data);
    return texture;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	auto* fb = static_cast<GraphicsHandler*>(glfwGetWindowUserPointer(window));

    if (!fb) return;

    fb->win_width = width;
    fb->win_height = height;
    glViewport(0, 0, height, height);
}
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	auto* gh = static_cast<GraphicsHandler*>(glfwGetWindowUserPointer(window));

	if(key == GLFW_KEY_SPACE && action == GLFW_PRESS) 
	{
		gh->stop = !gh->stop;
	}
	if (key == GLFW_KEY_1 && action == GLFW_PRESS)
	{
		gh->simstate = 0;
	}
	if (key == GLFW_KEY_2 && action == GLFW_PRESS)
	{
		gh->simstate = 1;
    }
    if (key == GLFW_KEY_3 && action == GLFW_PRESS)
    {
		gh->simstate = 2;
    }
    if (key == GLFW_KEY_4 && action == GLFW_PRESS)
    {
		gh->simstate = 3;
    }
    if (key == GLFW_KEY_5 && action == GLFW_PRESS)
    {
		gh->simstate = 4;
    }
}
