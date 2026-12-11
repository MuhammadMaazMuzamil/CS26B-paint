// Roll No.: BSCS26052

#include "picture.h"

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