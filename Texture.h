#include <string>

class Texture 
{
  public:
    Texture(std::string path);
    
    void setFilter(unsigned int xWrap, unsigned int yWrap, unsigned int minFilter, unsigned int magFilter);
    inline unsigned int getId() const {return id;}

  private:
    unsigned int id;
};
