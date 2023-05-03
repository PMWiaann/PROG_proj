#include "Color.hpp"

namespace prog {
    Color::Color() {
        r = 0;
        g = 0;
        b = 0;
    }
    Color::Color(const Color& other) {
        this->r = other.red();
        this->g = other.green();
        this->b = other.blue();
    }
    Color::Color(rgb_value r, rgb_value g, rgb_value b) {
        this->r = r;
        this->g = g;
        this->b = b;
    }
    Color::Color(int r, int g, int b){
        this->r = (rgb_value) r;
        this->g = (rgb_value) g;
        this->b = (rgb_value) b;
    }

    rgb_value Color::red() const{
        return r;
    }
    rgb_value Color::green() const{
        return g;
    }
    rgb_value Color::blue() const{
        return b;
    }

    rgb_value& Color::red(){
        return r;
    }
    rgb_value& Color::green(){
        return g;
    }
    rgb_value& Color::blue(){
        return b;
    }


    bool Color::operator==(Color a){
        return (this->r == a.r && this->g == a.g && this->b == a.b);
    }
}
