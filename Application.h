#pragma once
#include "glm.h"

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
#include "Texture.cpp"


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
	
	VertexBuffer vb(vertices, memoryOfData);
	IndexBuffer ib(indices, 6 * sizeof(unsigned int));
	
	//position
	GLCall(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0));
	GLCall(glEnableVertexAttribArray(0));
  //color
  GLCall(glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*) (3*sizeof(float))));
	GLCall(glEnableVertexAttribArray(1));
  //texture coords
  GLCall(glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*) (6*sizeof(float))));
	GLCall(glEnableVertexAttribArray(2));


  float right = 0.5;
  float bottom = -0.5;
  float left = -0.5;
  float top = 0.5;
  float quad[20] = {
    //x, y, z, lx, ly
    right, bottom, 0, 1.0, -1.0,
    right, top, 0, 1.0, 1.0,
    left, top, 0, -1.0, 1.0,
    left, bottom, 0, -1.0, -1.0,
  };

  unsigned int glBuffer;
  glGenBuffers(1, &glBuffer);
  glBindBuffer(GL_ARRAY_BUFFER, glBuffer);
  glBufferData(GL_ARRAY_BUFFER, sizeof(float)*20, quad, GL_STATIC_DRAW);



	ShaderStrings strings = getStrings("../shader.glsl");
	unsigned int shader = CreateShader(strings.VertexShader, strings.FragmentShader);
	glUseProgram(shader);


 /* Texture texture1(ASSET_PATH "/sun.png");
  texture1.setFilter(GL_CLAMP_TO_BORDER, GL_CLAMP_TO_BORDER, GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
  glActiveTexture(GL_TEXTURE0);

  Texture texture2(ASSET_PATH "/wall.jpg");
  texture2.setFilter(GL_CLAMP_TO_BORDER, GL_CLAMP_TO_BORDER, GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
  glActiveTexture(GL_TEXTURE1);

  Texture texture3(ASSET_PATH "/sun.png");
  texture3.setFilter(GL_CLAMP_TO_BORDER, GL_CLAMP_TO_BORDER, GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
  glActiveTexture(GL_TEXTURE2);*/



/*  float radius = 0.5f;
  int num_segments = 32; // The number of sides for the approximation

  // Create a vector to hold the vertices
  std::vector<glm::vec2> circle_vertices;

  // Add the center point
  circle_vertices.push_back(glm::vec2(0.0f, 0.0f));

  for (int i = 0; i <= num_segments; ++i) {
    float angle = static_cast<float>(i) / static_cast<float>(num_segments) * 2.0f * glm::pi<float>();
    float x = radius * glm::cos(angle);
    float y = radius * glm::sin(angle);
    circle_vertices.push_back(glm::vec2(x, y));
  }*/
                                         //
	while (!m_window.windowShouldClose())
  {
      /* Render here */
	    glClear(GL_COLOR_BUFFER_BIT);     



      //GLCall(glDrawArrays(GL_TRIANGLE_FAN, 0, circle_vertices.size()));

      /*unsigned int transformLoc = glGetUniformLocation(shader, "transform");
      // first container
      // ---------------
      glActiveTexture(GL_TEXTURE0);
      GLCall(glBindTexture(GL_TEXTURE_2D, texture1.getId()));
      glm::mat4 transform = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
      transform = glm::translate(transform, glm::vec3(0.5f, -0.5f, 0.0f));
      transform = glm::rotate(transform, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

      glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

      // second transformation
      // ---------------------
      glActiveTexture(GL_TEXTURE1);
      GLCall(glBindTexture(GL_TEXTURE_2D, texture2.getId()));
      transform = glm::mat4(1.0f); // reset it to identity matrix
      transform = glm::translate(transform, glm::vec3(-0.5f, 0.5f, 0.0f));
      float scaleAmount = static_cast<float>(sin(glfwGetTime()));
      transform = glm::scale(transform, glm::vec3(scaleAmount, scaleAmount, scaleAmount));

      glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));                                                                                
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
      
      // third transformation
      // ---------------------
      glActiveTexture(GL_TEXTURE2);
      GLCall(glBindTexture(GL_TEXTURE_2D, texture3.getId()));
      transform = glm::mat4(1.0f); // reset it to identity matrix
      transform = glm::translate(transform, glm::vec3(0.5f, 0.5f, 0.0f));
      scaleAmount = static_cast<float>(sin(glfwGetTime()));
      transform = glm::scale(transform, glm::vec3(scaleAmount, scaleAmount, scaleAmount));

      glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));                                                                                
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);*/


      m_window.onUpdate();
  }
            
  glDeleteProgram(shader);

  
  m_window.Shutdown(); 
}


