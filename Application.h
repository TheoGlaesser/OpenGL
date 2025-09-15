#pragma once
#define GLM_ENABLE_EXPERIMENTAL
/////////////////GLM/////////////////////////
#include <glm/vec3.hpp> // glm::vec3
#include <glm/vec4.hpp> // glm::vec4
#include <glm/mat4x4.hpp> // glm::mat4
#include <glm/ext/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale
#include <glm/ext/matrix_clip_space.hpp> // glm::perspective
#include <glm/ext/scalar_constants.hpp> // glm::pi
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>

#include "Extern/glfw-3.3.8/test.h"
#include "glad/glad.h"
#include "Extern/glfw-3.3.8/include/GLFW/glfw3.h"
#include "Extern/debugbreak.h"
#include "Renderer.h"
#include "VertexBuffer.cpp"
#include "IndexBuffer.cpp"
#include "Shader.h"
#include "Constants.h"
#include "Window.h"

#define STB_IMAGE_IMPLEMENTATION
#include "Extern/stb_image.h"



class Application
{
  public:
    Application();

    void run();
  private:
    Window m_window;
};



Application::Application()
{
  m_window.Init();
  int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
}


void Application::run()
{
  ///////////DATA////////////////
  float vertices[] = {
    // positions          // colors           // texture coords
     0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
    -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
  };
	unsigned int indices[] =  {
			0, 1, 3, 2, 3, 1
	};

	unsigned int memoryOfData = 4 * 8 * sizeof(float);
	

	//CREATE BUFFERS
	VertexBuffer vb(vertices, memoryOfData);
	IndexBuffer ib(indices, 6 * sizeof(unsigned int));
	
  ////////VERTEX ATTRIB POINTERS/////////
	//position
	GLCall(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0));
	GLCall(glEnableVertexAttribArray(0));
  //color
  GLCall(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*) (3*sizeof(float))));
	GLCall(glEnableVertexAttribArray(1));
  //texture coords
  GLCall(glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*) (6*sizeof(float))));
	GLCall(glEnableVertexAttribArray(2));


	//CREATE THE SHADER STRINGS
	ShaderStrings strings = getStrings("../shader.glsl");

	//////////////CREATE THE SHADER//////////////
	unsigned int shader = CreateShader(strings.VertexShader, strings.FragmentShader);
	glUseProgram(shader);


  /////////////TEXTURES//////////////////
  unsigned int texture;
  GLCall(glGenTextures(1, &texture));
  GLCall(glBindTexture(GL_TEXTURE_2D, texture));

  //setup of texture filtering wrapping
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  //load and generate the texture
  int width, height, nChannels;
  std::string path = ASSET_PATH "/wall.jpg";
  unsigned char* data = stbi_load(path.c_str(), &width, &height, &nChannels, 0);
  if(data)
  {
    GLCall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data));
    GLCall(glGenerateMipmap(GL_TEXTURE_2D));
  }
  else
  {
    std::cout << "FAILED TO LOAD TEXTURE\n";
  }

  stbi_image_free(data);

  //connect texture variable(index=0) with ourTexture uniform
	GLCall(glUniform1i(glGetUniformLocation(shader, "ourTexture"), 0));

  /*
  int locationOffset = glGetUniformLocation(shader, "uOffset");
	ASSERT(locationOffset != -1);
	glUniform4f(locationOffset, 1.0f, 1.0f, 0.0f, 0.0f);	


	float rColor = 0.0f;
	float rOffset = 0.0f;
	float increment = 0.5f;*/


  
  /*glm::mat4 trans = glm::mat4(1.0f);
  std::cout << glm::to_string(trans) << std::endl;
  trans = glm::scale(trans, glm::vec3(1, 0.5, 0.5));
  std::cout << glm::to_string(trans) << std::endl;
  trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0));
  std::cout << glm::to_string(trans) << std::endl;

  unsigned int transformLoc = glGetUniformLocation(shader, "transform");
  glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));*/

	while (!m_window.windowShouldClose())
  {
      /* Render here */
	    glClear(GL_COLOR_BUFFER_BIT);     
    //  glActiveTexture(GL_TEXTURE0);
      //glBindTexture(GL_TEXTURE_2D, texture);

      GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT , nullptr));
       /*      
	    GLCall(glUniform4f(locationColor, 1.0f, 1.0f, rColor, 0.0f));
	    GLCall(glUniform4f(locationOffset, 0.0f, rOffset, 0.0f, 0.0f));
      GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT , nullptr));

	    if(rColor > 1.0f) increment = -0.05f;
	    if(rColor < 0.0f) increment = 0.05f;
	    rColor += increment;

      if(rOffset > 0.5f) increment = -0.05f;
	    if(rOffset < -0.5f) increment = 0.05f;
	    rOffset += increment;*/

      m_window.onUpdate();
  }
            
  glDeleteProgram(shader);

  m_window.Shutdown(); 
}


