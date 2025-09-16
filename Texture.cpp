#include "Texture.h"
#include "Renderer.h"

#define STB_IMAGE_IMPLEMENTATION
#include "Extern/stb_image.h"



Texture::Texture(std::string path)
{
  GLCall(glGenTextures(1, &id));
  GLCall(glBindTexture(GL_TEXTURE_2D, id));

  int width, height, nChannels;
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


}
 

void Texture::setFilter(unsigned int xWrap, unsigned int yWrap, unsigned int minFilter, unsigned int magFilter)
{
  //setup of texture filtering wrapping
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, xWrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, yWrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
}

