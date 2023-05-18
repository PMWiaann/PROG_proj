#include "Image.hpp"

namespace prog
{
  Image::Image(const Image *copy) {
    w = copy->width();
    h = copy->height();

    img.reserve(h); // Reserve capacity for rows

    // Reserve capacity for each row and copy the values from the other object
    for (const std::vector<Color>& row : copy->img) {
        std::vector<Color> new_row;
        new_row.reserve(w); // Reserve capacity for columns
        for (const Color& pixel : row) {
            new_row.push_back(pixel);
        }
        img.push_back(new_row);
    }
}



  Image::Image(int w, int h, const Color &fill) {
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
};
