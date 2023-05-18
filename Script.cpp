#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include "Script.hpp"
#include "PNG.hpp"
#include "XPM2.hpp"

using namespace std;

namespace prog {
    // Use to read color values from a script file.
    istream& operator>>(istream& input, Color& c) {
        int r, g, b;
        input >> r >> g >> b;
        c.red() = r;
        c.green() = g;
        c.blue() = b;
        return input;
    }

    Script::Script(const string& filename) :
            image(nullptr), input(filename) {

    }
    void Script::clear_image_if_any() {
        if (image != nullptr) {
            delete image;
            image = nullptr;
        }
    }
    Script::~Script() {
        clear_image_if_any();
    }

    void Script::run() {
        string command;
        while (input >> command) {
            cout << "Executing command '" << command << "' ..." << endl;
            if (command == "open") {
                open();
                continue;
            }
            if (command == "blank") {
                blank();
                continue;
            }
            // Other commands require an image to be previously loaded.
            if (command == "save") {
                save();
                continue;
            } 
            if (command == "invert"){
                invert();
                continue;
            }
            if (command == "to_gray_scale"){
                to_gray_scale();
                continue;
            }
            if (command == "replace"){
                int r1,g1,b1,r2,g2,b2;
                input >> r1 >> g1 >> b1 >> r2 >> g2 >> b2;
                replace({(rgb_value) r1,(rgb_value) g1,(rgb_value) b1},{(rgb_value) r2,(rgb_value) g2,(rgb_value) b2});
                continue;
            }
            if (command == "fill"){
                int x,y,w,h, r,g,b;
                input >> x >> y >> w >> h >> r >> g >> b;
                fill(x,y,w,h,{r,g,b});
                continue;
            }
            if (command == "h_mirror"){
                h_mirror();
                continue;
            }
            if (command == "v_mirror"){
                v_mirror();
                continue;
            }
            if (command == "add"){
                string filename;
                int x,y,  r,g,b;
                input >> filename >> r >> g >> b >> x >> y;
                Color c(r,g,b);
                add(filename,c,x,y);
                continue;
            }
            if (command == "crop"){
                int x,y,w,h;
                input >> x >> y >> w >> h;
                crop(x,y,w,h);
                continue;
            }
            if (command == "rotate_left"){
                rotate_left();
                continue;

            }
            if (command == "rotate_right"){
                rotate_right();
                continue;
            }
            if(command == "xpm2_open"){
                clear_image_if_any();
                string fname;
                input >> fname;
                image = loadFromXPM2(fname);
                continue;
            }
            if(command == "xpm2_save"){
                string fname;
                input >> fname;
                saveToXPM2(fname,image);
                continue;
            }
            if (command == "median_filter"){
                int ws;
                input >> ws;
                median_filter(ws);
                continue;
            }

        }
    }
    void Script::open() {
        // Replace current image (if any) with image read from PNG file.
        clear_image_if_any();
        string filename;
        input >> filename;
        image = loadFromPNG(filename);
    }
    void Script::blank() {
        // Replace current image (if any) with blank image.
        clear_image_if_any();
        int w, h;
        Color fill;
        input >> w >> h >> fill;
        image = new Image(w, h, fill);
    }
    void Script::save() {
        // Save current image to PNG file.
        string filename;
        input >> filename;
        saveToPNG(filename, image);
    }



    void Script::invert(){
        for(int y = 0; y < image->height(); y++){
            for(int x = 0; x < image->width(); x++){
                rgb_value& r = image->at(x,y).red();
                r = 255 - r;
                rgb_value& g = image->at(x,y).green();
                g = 255 - g;
                rgb_value& b = image->at(x,y).blue();
                b = 255 - b;
                image->changeColour(x,y,{r,g,b});
            }
        }
    }
    void Script::to_gray_scale(){
        for(int y = 0; y < image->height(); y++){
            for(int x = 0; x < image->width(); x++){
                rgb_value& r = image->at(x,y).red();
                rgb_value& g = image->at(x,y).green();
                rgb_value& b = image->at(x,y).blue();
                rgb_value  v = (r+g+b)/3;
                image->changeColour(x,y,{v,v,v});
            }
        }
    }
    void Script::replace(Color a, Color b) {
        for (int y = 0; y < image->height(); y++) {
            for (int x = 0; x < image->width(); x++) {     
                if (a==image->at(x,y)) image->changeColour(x, y, b);
            }
        }
    }
    void Script::fill(int x, int y, int w, int h, Color c){
        for (int i = y; i < y+h; i++) {
            for (int j = x; j < x + w; j++) {
                image->changeColour(j, i, c);
            }
        }
    }


    void Script::h_mirror() {
        Image tmp = image;
        int width = image->width();
        int height = image->height();

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width/2; x++) {
                image->changeColour(x,y,tmp.at(width-x-1,y));
                image->changeColour(width-x-1,y,tmp.at(x,y));
            }
        }
    }


    void Script::v_mirror() {
        Image tmp = image;
        int width = image->width();
        int height = image->height();

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                image->changeColour(x,y,tmp.at(x,height-y-1));
                image->changeColour(x,height-y-1,tmp.at(x,y));
            }
        }
    }



    void Script::add(const string &filename, Color c, int x, int y){
        Image* png_img = loadFromPNG(filename);
        
        for (int i = 0; i < png_img->height(); i++) {
            for (int v = 0; v < png_img->width(); v++) {   // for every pixel in png_img
                Color png_color = png_img->at(v,i);        // get its color

                if (!(c == png_color)) {
                    image->changeColour(x+v,y+i,png_color);    // if it isn't a neutral color, add pixel to image
                }
            }
        }
        delete png_img;
    }


    
    void Script::crop(int x, int y, int w, int h) {
        Image new_img(w,h);

        for (int i = 0; i < h;i++){
            for (int v = 0; v < w; v++) {               //for every pixel in the part that we want to crop 
                Color pixel = image->at(x+v,y+i);       //take the color of the pixel
                new_img.changeColour(v,i,pixel);        //store it in new_img
            }
        }
        *image = new_img;                               //make current image pointer point to new_img
    }



    void Script::rotate_left() {
        int height = image->height();
        int width = image->width();

        Image new_img(height,width);

        for (int y = 0; y < height; ++y){
            for (int x = 0; x < width; ++x){
                Color pixel = image->at(x,y);
                new_img.changeColour(y,width-x-1,pixel);
            }
        }
        *image = new_img;
    }



    void Script::rotate_right() {                       
        int height = image->height();                 
        int width = image->width();

        Image new_img(height,width);

        for (int y = 0; y < height; ++y){
            for (int x = 0; x < width; ++x){
                Color pixel = image->at(x,y);
                new_img.changeColour(height-y-1,x,pixel);
            }
        }
        *image = new_img;
    }


    void Script::median_filter(int ws){

        int width = image->width();
        int height = image->height();

        Image filteredImage(width, height);

        for (int y = 0; y < height; ++y){                      //go through every pixel
            for (int x = 0; x < width; ++x){

                std::vector<int> red_values(ws*ws);            //instatiate vectors and pre-allocating memory
                std::vector<int> green_values(ws*ws);          //(ws*ws*sizeof(int))
                std::vector<int> blue_values(ws*ws);

                int min_x = max(0, x - ws / 2);                //define limits of window 
                int max_x = min(width - 1, x + ws / 2);
                int min_y = max(0, y - ws / 2);
                int max_y = min(height - 1, y + ws / 2);


                int index = 0;                                      
                for (int ny = min_y; ny <= max_y; ++ny){        //for every neighbor pixel
                    for (int nx = min_x; nx <= max_x; ++nx){
                            Color pixel = image->at(nx, ny);    //get rgb values and store them in vector
                            red_values[index] = pixel.red(); 
                            green_values[index] = pixel.green();
                            blue_values[index] = pixel.blue();
                            index++;
                    }
                }

                red_values.resize(index);                       //if window < ws*ws, resize vectors to actual size
                green_values.resize(index);
                blue_values.resize(index);
                sort(red_values.begin(), red_values.end());     // sort vectors
                sort(green_values.begin(), green_values.end());
                sort(blue_values.begin(), blue_values.end());
    
                int size = index;
                int mid = size / 2;

                int median_red = (size % 2 == 0) ? (red_values[mid - 1] + red_values[mid]) / 2 : red_values[mid];
                int median_green = (size % 2 == 0) ? (green_values[mid - 1] + green_values[mid]) / 2 : green_values[mid];
                int median_blue = (size % 2 == 0) ? (blue_values[mid - 1] + blue_values[mid]) / 2 : blue_values[mid];
                    
                //get medians of each r/g/b value

                Color median_pixel(median_red, median_green, median_blue);

                filteredImage.at(x,y) = (median_pixel);
            }
        }
        *image = filteredImage;
    }

}