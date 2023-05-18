#include "XPM2.hpp"
#include "Color.hpp"
#include "Image.hpp"
#include <vector>
#include <map>
#include <string.h>
#include <fstream>
#include <sstream>


using namespace std;

namespace prog {
    Image* loadFromXPM2(const std::string& file) {
        string line;
        ifstream  f(file);
        getline(f,line); //ignorar primeira linha
        getline(f,line); //2a linha
        int w, h, nColours;
        istringstream iss(line);
        iss >> w >> h >> nColours;
        map<char,Color> dic;




        for(int i = 0; i < nColours; i++){
            getline(f,line);
            istringstream iss(line);
            string chr, trash, colour;
            iss >> chr >> trash >> colour;
            dic.insert({chr[0],{colour}});
        }

        Image* out = new Image(w,h,{0,0,0});

        for(int y = 0; y < h; y++){
            getline(f,line);
            for(int x = 0; x < w; x++){
                out->changeColour(x,y,dic.find(line[x])->second);
            }
        }

        return out;
    }

    string toHex(const Color c) {
        string out = "#000000";
        char chars[] = "0123456789abcdef";
        out[1] = chars[c.red()/16];
        out[2] = chars[c.red()%16];
        out[3] = chars[c.green()/16];
        out[4] = chars[c.green()%16];
        out[5] = chars[c.blue()/16];
        out[6] = chars[c.blue()%16];
        return out;
    }

    void saveToXPM2(const std::string& file, const Image* image) {
        ofstream f(file);
        f << "! XPM2\n";
        f << image->width() << ' ' << image->height() << ' ';
        map<string,char> dic;
        string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ!*.,-";
        for(int y = 0; y < image->height(); y++){
            for(int x = 0; x < image->width(); x++){
                Color c = image->at(x,y);
                string colourHex = toHex(c);
                if(dic.find(colourHex)==dic.end()){
                    dic.insert({colourHex,chars[dic.size()]});
                }
            }
        }
        f << dic.size() << ' ' << "1";
        for(auto i : dic){
            f << '\n' << i.second << " c " << i.first;
        }
        for(int y = 0; y < image->height(); y++){
            f << '\n';
            for(int x = 0; x < image->width(); x++){
                f << dic.find(toHex(image->at(x,y)))->second;
            }
        }
    }
}

