#pragma once
#include "VertexBuffer.cpp"
#include "VertexBufferLayout.h"

class VertexArray {
private:
	unsigned int m_RendererID;
	unsigned int Stride;
public:
	VertexArray();
	~VertexArray();

	void AddBuffer(VertexBuffer& vb; VertexBufferLayout& layout); 
};
