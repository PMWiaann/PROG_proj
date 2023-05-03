#include "Image.hpp"

namespace prog
{
    Image::Image(Image* copy){
        this->w = copy->w;
        this->h = copy->h;

        std::vector<Color> line;
        for(int i = 0; i < copy->w; i++){
            line.push_back({0,0,0});
        }
        for(int i = 0; i < copy->h; i++){
            img.push_back(line);
        }



        for (int y = 0; y < copy->height(); y++) {
            for (int x = 0; x < copy->width(); x++) {
                Color newColour = copy->at(x,y);
                this->changeColour(x,y,newColour);
            }
        }

    }

  Image::Image(int w, int h, const Color &fill)
  {
      this->w = w;
      this->h = h;

      std::vector<Color> line;
      for(int i = 0; i < w; i++){
          line.push_back(fill);
      }
      for(int i = 0; i < h; i++){
          img.push_back(line);
      }
  }
  Image::~Image()
  {
  }
  int Image::width() const
  {
    return w;
  }
  int Image::height() const
  {
    return h;
  }



  Color& Image::at(int x, int y)
  {
    return img[y][x];
  }

  const Color& Image::at(int x, int y) const
  {
    return img[y][x];
  }



  void Image::changeColour(int x, int y, Color color){
      img[y][x] = color;
  }
}
