#pragma once

#include "glad/glad.h"
#include "Extern/glfw-3.3.8/include/GLFW/glfw3.h"
#include "Extern/debugbreak.h"
#include "Constants.h"


class Window
{
  public:
    Window() = default;
    int Init();
    void Shutdown();
    void onUpdate();
    bool windowShouldClose();
  private:
    GLFWwindow* m_window;
};



bool Window::windowShouldClose() {
  return glfwWindowShouldClose(m_window);
}


void Window::onUpdate() {
  /* Swap front and back buffers */
  glfwSwapBuffers(m_window);
                                     
  /* Poll for and process events */
  glfwPollEvents();
}



void Window::Shutdown() {
  glfwDestroyWindow(m_window);
  glfwTerminate();
}



int Window::Init() 
{
  int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

  if(!glfwInit()) {
		return -1;
	}
	
	GLFWwindow* window;

	glfwWindowHint(GLFW_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_VERSION_MINOR, 3);
	//glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

	window = glfwCreateWindow(CONSTANTS::Width, CONSTANTS::Height, "HEYY", nullptr, nullptr);
	
	if(!window) {
		glfwTerminate();
		return -1;
	}
	

	glfwSwapInterval(1);
	
	glfwMakeContextCurrent(window);

  m_window = window;
}
	

 

