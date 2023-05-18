#ifndef __prog_Color_hpp__
#define __prog_Color_hpp__
#include <string>

namespace prog
{
  typedef unsigned char rgb_value;
  class Color
  {
    private:
      // TODO: private fields required for color representation.
      rgb_value r,g,b;
    public:
      Color();                                      //Default constructor 
      Color(const Color* c);                        //copy constructor
      Color(const Color& c);                        //another copy constructor
      Color(rgb_value r, rgb_value g, rgb_value b);
      Color(int r, int g, int b);
      Color(std::string s);


      rgb_value red() const;
      rgb_value green() const;
      rgb_value blue() const;

      rgb_value& red();
      rgb_value& green();
      rgb_value& blue();

      bool operator==(Color a);


      
  };
}
#endif
