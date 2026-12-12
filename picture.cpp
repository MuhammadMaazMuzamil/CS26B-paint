// Roll No.: BSCS26052

#include "picture.h"
#include <iostream>
#include <fstream>
using namespace std;

void red(Picture &img){
    int row = 0;
    while (row < img.H) {
        int col = 0;
        while (col < img.W) {
            int v = img.pic[row][col][0] + 80;
            if (v > 255) {
                v = 255;
            }
            img.pic[row][col][0] = v;
            col++;
        }
        row++;
    }
}

bool load_bmp(const char* filename, Picture& img) {
    ifstream ip(filename, ios::in | ios::binary);
    if (!ip) {
        cout << "Error opening file: " << filename << endl;
        return false;
    }
    unsigned char header[54];
    ip.read((char*)header, 54);
    if (header[0] != 'B' || header[1] != 'M') {
        cout << "Not a valid BMP file: " << endl;
        return false;
    }
    int w = header[21] * 16777216u + header[20] * 65536u + header[19] * 256u + header[18];
    int h = header[25] * 16777216u + header[24] * 65536u + header[23] * 256u + header[22];

    if (w <= 0 || h <= 0 || w > 1000 || h > 1000) {
        cout << "Image dimensions exceed maximum size of 1000x1000." << endl;
        return false;
    }

    img.W = w;
    img.H = h;
    int row = w * 3;
    int padding;
    if (row % 4 == 0) {
        padding = 0;
    } else {
        padding = 4 - (row % 4);
    }

    int r = h - 1;
    while (r >= 0) {
        int c = 0;
        while (c < w) {
            char bgr[3];
            ip.read(bgr, 3);
            img.pic[r][c][0] = bgr[2];
            img.pic[r][c][1] = bgr[1];
            img.pic[r][c][2] = bgr[0];
            c++;
        }
        int p = padding;
        while (p > 0) {
            char pad;
            ip.read(&pad, 1);
            p--;
        }
        r--;
    }

    return true;
}