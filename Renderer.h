#pragma once
#include "Renderer.cpp"
#include "Extern/debugbreak.h"

#define ASSERT(x) if (!(x)) debug_break()
#define GLCall(x) GLClearError(); x; ASSERT(GLLogCall(#x, __FILE__, __LINE__));

#define WIDTH 620
#define HEIGHT 480



void GLClearError();
bool GLLogCall(const char* function, const char* file, int line);
