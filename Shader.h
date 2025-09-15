#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "Extern/glfw-3.3.8/test.h"
#include "glad/glad.h"
#include "Extern/glfw-3.3.8/include/GLFW/glfw3.h"
#include "Extern/debugbreak.h"


struct ShaderStrings {
	std::string VertexShader;
	std::string FragmentShader;
};


ShaderStrings getStrings(const std::string& filepath) {
	std::ifstream stream(filepath);
  if(stream) std::cout << "Opended succesfull\n";
  else std::cout << "Didnt open succesfull\n";
	

	enum class ShaderType {
		NONE = -1, VERTEX = 0, FRAGMENT = 1
	};
	
	std::string line;
	std::stringstream ss[2];	
	ShaderType type = ShaderType::NONE;
	
	ShaderStrings result;

	while(getline(stream, line)) {
		if(line.find("#shader") != std::string::npos) {
			if(line.find("vertex") 	!= std::string::npos) {
				//SET MODE TO VERTEX
				type = ShaderType::VERTEX;
			}
 			else if(line.find("fragment") != std::string::npos) {
				//SET MODE TO FRAGMENT
				type = ShaderType::FRAGMENT;
			}
			else {
				ss[(int)type] << line;
			}
		}
		else {
			ss[(int)type] << line << "\n";
		}	
	}

	result.VertexShader = ss[(int)ShaderType::VERTEX].str();
	result.FragmentShader = ss[(int)ShaderType::FRAGMENT].str();
	return result;
}


//CREATE SHADER FUNCTION

unsigned int CompileShader(unsigned int type, std::string source) {
	unsigned int id = glCreateShader(type);
	const char* src = source.c_str();
	
	glShaderSource(id, 1, &src, nullptr); 
	glCompileShader(id);

	int result;
	glGetShaderiv(id, GL_COMPILE_STATUS, &result);
	if(result != GL_TRUE) {
		int StringLength;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &StringLength);
		char* message = (char*)alloca(StringLength* sizeof(char));                                                   	
                glGetShaderInfoLog(id, StringLength, &StringLength, message);
                std::cout << "Failed to Compile" << (type == GL_VERTEX_SHADER ? "Vertex Shader!" : "Fragment Shader!") << std::endl;
                std::cout << message << std::endl;
                glDeleteShader(id);
                return 0;	
	}
	return id;
}


unsigned int CreateShader(std::string VertexString, std::string FragmentString) {
	unsigned int program = glCreateProgram();
	unsigned int vs = CompileShader(GL_VERTEX_SHADER, VertexString);
	unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, FragmentString);

	glAttachShader(program, vs);
	glAttachShader(program, fs);
	glLinkProgram(program);
	glValidateProgram(program);
	glDeleteShader(vs);
	glDeleteShader(fs);
	
	return program;
}


