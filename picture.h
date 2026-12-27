// Roll No.: BSCS26052

#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

void copy_picture(Picture& img, Picture& copy);
void save_undo(Picture& img);
void undo(Picture& img);
void redo(Picture& img);

void red(Picture& img);
void grey(Picture& img);
void tint(Picture& img, int r, int g, int b);

void set_pixel(Picture& img, int x, int y, unsigned char r, unsigned char g, unsigned char b);
void line(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b);
void triangle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b);
void circle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b);
void arc(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b);
void shape(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b);

void mirror(Picture& img);
void crop(Picture& img, int x1, int y1, int x2, int y2);
void border(Picture& img, unsigned char r, unsigned char g, unsigned char b);
void frame(Picture& img, unsigned char r, unsigned char g, unsigned char b);
void stretch(Picture& img, int newW, int newH);
void scale(Picture& img, double factor);

void draw_char(Picture& img, int x, int y, char c, int size, unsigned char r, unsigned char g, unsigned char b);
void text(Picture& img, int x, int y, char msg[], int size, unsigned char r, unsigned char g, unsigned char b);

void fill(Picture& img, int start_x, int start_y, unsigned char new_r, unsigned char new_g, unsigned char new_b);

bool load_bmp(const char* filename, Picture& img);
bool save_bmp(const char* filename, Picture& img);

// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/
#endif // PICTURE_H