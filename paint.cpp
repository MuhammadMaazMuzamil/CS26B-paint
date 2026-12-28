    // Roll No.: BSCS26052

    #include "picture.h"
    #include "helper.h"

    struct Button {
        int x, y, w, h;
        const char* label;
    };

    struct InputBox {
        int x, y, w, h;
        char input[64];
        int len;
        int max_len;
        bool active;
        bool decimal;
        bool text;
    };

    Picture screen;
    const int WIN_W = 900, WIN_H = 650, TOP_H = 50, SIDE_W = 180;

    Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

    void show_error(char status_msg[], int& status_timer, const char* err) {
        int i = 0;
        while (err[i] != '\0') {
            status_msg[i] = err[i];
            i++;
        }
        status_msg[i] = '\0';
        status_timer = 180;
    }

    void fill_rectangle (Picture& pic, int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b) {
        int row = y;
        while (row < y + h) {
            int col = x;
            while (col < x + w) {
                set_pixel(pic, col, row, r, g, b);
                col++;
            }
            row++;
        }
    }

    void draw_canvas(Picture& img, Picture& screen, int x, int y, int w, int h) {
        int row = 0;
        while (row < h) {
            int src_r = (row * img.H) / h;
            int col = 0;
            while (col < w) {
                int src_c = (col * img.W) / w;
                if (x + col >= SIDE_W && x + col < WIN_W && y + row >= TOP_H && y + row < WIN_H) {
                    screen.pic[y + row][x + col][0] = img.pic[src_r][src_c][0];
                    screen.pic[y + row][x + col][1] = img.pic[src_r][src_c][1];
                    screen.pic[y + row][x + col][2] = img.pic[src_r][src_c][2];
                }
                col++;
            }
            row++;
        }
    }

    bool draw_button(Picture& screen, Button& btn, Position pos, bool clicked, bool active) {
        bool hover = (pos.x >= btn.x && pos.x < btn.x + btn.w && pos.y >= btn.y && pos.y < btn.y + btn.h);
        if (active || hover) {
            fill_rectangle(screen, btn.x, btn.y, btn.w, btn.h, 46, 98, 168);
        }
        else {
            fill_rectangle(screen, btn.x, btn.y, btn.w, btn.h, 48, 54, 66);
        }
        fill_rectangle(screen, btn.x, btn.y, 1, btn.h, 65, 72, 86);
        fill_rectangle(screen, btn.x, btn.y, btn.w, 1, 65, 72, 86);
        fill_rectangle(screen, btn.x, btn.y + btn.h - 1, btn.w, 1, 65, 72, 86);
        fill_rectangle(screen, btn.x + btn.w - 1, btn.y, 1, btn.h, 65, 72, 86);

        int len = 0;
        while (btn.label[len] != '\0') {
            len++;
        }
        int textx = btn.x + (btn.w - len * 12) / 2;
        int texty = btn.y + (btn.h - 16) / 2;

        text(screen, textx, texty, (char*)btn.label, 2, 230, 234, 240);
        return hover && clicked;
    }

    void update_and_draw_input(Picture& screen, InputBox& box, Position pos, bool clicked) {
        if (clicked) {
            box.active = (pos.x >= box.x && pos.x < box.x + box.w && pos.y >= box.y && pos.y < box.y + box.h);
        }

        if (box.active) {
            char c = '0';
            while (c <= '9') {
                if ((is_key_pressed(c) || is_key_pressed(320 + (c - '0'))) && box.len < box.max_len) {
                    box.input[box.len] = c;
                    box.len++;
                    box.input[box.len] = '\0'; 
                }
                c++;
            }

            if (box.decimal && (is_key_pressed('.') || is_key_pressed(330)) && box.len < box.max_len) {
                int i = 0;
                bool already_added = false;
                while (i < box.len) {
                    if (box.input[i] == '.') {
                        already_added = true;
                        break;
                    }
                    i++;
                }
                if (!already_added) {
                    box.input[box.len] = '.';
                    box.len++;
                    box.input[box.len] = '\0';
                }
            }

            if (is_key_pressed(259) && box.len > 0) {
                box.len--;
                box.input[box.len] = '\0';
            }   

            if (box.text) {
                bool shift = is_key_down(340) || is_key_down(344);
                char c = 'A';
                while (c <= 'Z') {
                    if (is_key_pressed(c) && box.len < box.max_len) {
                        if (shift) {
                            box.input[box.len] = c;
                        }
                        else {
                            box.input[box.len] = c + 32;
                        }
                        box.len++;
                        box.input[box.len] = '\0';
                    }
                    c++;
                }

                if (is_key_pressed(' ') && box.len < box.max_len) {
                    box.input[box.len] = ' ';
                    box.len++;
                    box.input[box.len] = '\0';
                }
                
                if (is_key_pressed('-') && !shift && box.len < box.max_len) {
                    box.input[box.len] = '-';
                    box.len++;
                    box.input[box.len] = '\0';
                }

                if (is_key_pressed('-') && shift && box.len < box.max_len) {
                    box.input[box.len] = '_';
                    box.len++;
                    box.input[box.len] = '\0';
                }
            }
        }

        fill_rectangle(screen, box.x, box.y, box.w, box.h, 48, 54, 66);
        if (box.active) {
            fill_rectangle(screen, box.x, box.y, box.w, 1, 46, 98, 168);
            fill_rectangle(screen, box.x, box.y, 1, box.h, 46, 98, 168);
            fill_rectangle(screen, box.x + box.w - 1, box.y, 1, box.h, 46, 98, 168);
            fill_rectangle(screen, box.x, box.y + box.h - 1, box.w, 1, 46, 98, 168);
        }
        else {
            fill_rectangle(screen, box.x, box.y, box.w, 1, 65, 72, 86);
            fill_rectangle(screen, box.x, box.y, 1, box.h, 65, 72, 86);
            fill_rectangle(screen, box.x + box.w - 1, box.y, 1, box.h, 65, 72, 86);
            fill_rectangle(screen, box.x, box.y + box.h - 1, box.w, 1, 65, 72, 86);
        }
        text(screen, box.x + 8, box.y + 8, box.input, 2, 230, 234, 240);
    }

    double read_number(InputBox& box) {
        double val = 0, frac = 0.1;
        bool after_dot = false;

        int i = 0;
        while (i < box.len) {
            if (box.input[i] == '.'){
                after_dot = true;
            }
            else if (!after_dot) {
                val = val * 10 + (box.input[i] - '0');
            }
            else {
                val += (box.input[i] - '0') * frac;
                frac *= 0.1;    
            }
            i++;
        }
        return val;
    }

    void write_number(InputBox& box, int val) {
        char rev[16];
        int len = 0;

        if (val == 0) {
            box.input[0] = '0';
            box.input[1] = '\0';
            box.len = 1;
            return;
        }

        while (val > 0 && len < box.max_len) {
            rev[len] = (val % 10) + '0';
            val /= 10;
            len++;
        }

        int i = 0;
        while (i < len) {
            box.input[i] = rev[len - 1 - i];
            i++;
        }
        box.len = len;
        box.input[len] = '\0';
    }

    bool draw_color(Picture& screen, int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, Position pos, bool clicked, bool active) {
        bool hover = (pos.x >= x && pos.x < x + w && pos.y >= y && pos.y < y + h);
        fill_rectangle(screen, x, y, w, h, r, g, b);

        if (active || hover) {
            fill_rectangle(screen, x, y, w, 2, 255, 255, 255);
            fill_rectangle(screen, x, y + h - 2, w, 2, 255, 255, 255);
            fill_rectangle(screen, x, y, 2, h, 255, 255, 255);
            fill_rectangle(screen, x + w - 2, y, 2, h, 255, 255, 255);
        }
        return hover && clicked;
    }

    int main() {
        screen.W = WIN_W;
        screen.H = WIN_H;

        img.W = 400; 
        img.H = 300;

        int y = 0;
        while (y < img.H) {
            int x = 0;
            while (x < img.W) {
                img.pic[y][x][0] = 30;
                img.pic[y][x][1] = 120;
                img.pic[y][x][2] = 220;
                x++;
            }
            y++;
        }

        int x1 = 0, y1 = 0, x2 = img.W - 1, y2 = img.H - 1, x3 = 0, y3 = 0;
        //0=brush, 1=crop, 2=line, 3=rectangle, 4=triangle, 5=circle, 6=arc, 7=text, 8=fill, 9=poly
        int tool = 0;
        bool dragging = false;
        int arc_clicks = 0;
        int last_x = -1, last_y = -1;

        unsigned char r = 0, g = 0, b = 0;

        char status_msg[64] = "";
        int status_timer = 0;
        bool show_help = false;
        Button btn_help = {860, 608, 30, 30, "H"};

        Button btn_load = {12, 10, 65, 30, "LOAD"};
        Button btn_save = {85, 10, 65, 30, "SAVE"};
        Button btn_undo = {158, 10, 65, 30, "UNDO"};
        Button btn_redo = {231, 10, 65, 30, "REDO"};

        InputBox text_box = {320, 10, 260, 30, "", 0, 20, false, true, true};
        Button btn_text = {588, 10, 65, 30, "TEXT"};

        Button btn_red = {12, 60, 65, 30, "RED"};
        Button btn_grey = {94, 60, 65, 30, "GREY"};
        
        InputBox tint_r = {12, 120, 48, 30, "", 0, 3, false, false, false};
        InputBox tint_g = {66, 120, 48, 30, "", 0, 3, false, false, false};
        InputBox tint_b = {120, 120, 48, 30, "", 0, 3, false, false, false};
        Button btn_tint = {12, 158, 156, 30, "TINT"};

        InputBox stretch_x = {12, 216, 74, 30, "", 0, 4, false, false, false};
        InputBox stretch_y = {94, 216, 74, 30, "", 0, 4, false, false, false};
        Button btn_stretch = {12, 254, 156, 30, "STRETCH"};
        write_number(stretch_x, img.W);
        write_number(stretch_y, img.H);
        
        InputBox scale_fact = {12, 292, 74, 30, "", 0, 5, false, true, false};
        Button btn_scale = {94, 292, 74, 30, "SCALE"};

        Button btn_mirror = {12, 330, 156, 30, "MIRROR"};

        Button btn_border = {12, 368, 156, 30, "BORDER"};
        Button btn_frame = {12, 406, 156, 30, "FRAME"};

        Button btn_crop = {12, 444, 74, 30, "CROP"};
        Button btn_line = {94, 444, 74, 30, "LINE"};

        Button btn_rect = {12, 482, 74, 30, "RECT"};
        Button btn_tri  = {94, 482, 74, 30, "TRI"};

        Button btn_circ = {12, 520, 74, 30, "CIRC"};
        Button btn_arc  = {94, 520, 74, 30, "ARC"};
        
        Button btn_brush = {12, 556, 74, 30, "BRUSH"};
        Button btn_fill = {94, 556, 74, 30, "FILL"};
        
        InputBox poly_sides = {12, 596, 74, 30, "", 0, 2, false, false, false};
        Button btn_poly = {94, 596, 74, 30, "POLY"};
        //0=closed, 1=load, 2=save
        int dialog_mode = 0;
        InputBox file_box = {310, 300, 280, 30, "", 0, 24, false, true, true};
        Button btn_dlg_ok = {310, 345, 130, 30, "OK"};
        Button btn_dlg_cancel = {460, 345, 130, 30, "Cancel"};
        while (display(screen, 60)) {
            int area_w = WIN_W - SIDE_W;
            int area_h = WIN_H - TOP_H;

            double view_scale = 1.0;
            if (img.W > area_w || img.H > area_h) {
                double sx = (double)area_w / img.W;
                double sy = (double)area_h / img.H;
                if (sx < sy) {
                    view_scale = sx;
                }
                else {
                    view_scale = sy;
                }
            }

            int draw_w = (int)(img.W * view_scale);
            int draw_h = (int)(img.H * view_scale);
            int img_x = SIDE_W + (area_w - draw_w) / 2;
            int img_y = TOP_H + (area_h - draw_h) / 2;

            Position pos = get_mouse_pos();
            int mx = (int)((pos.x - img_x) / view_scale);
            int my = (int)((pos.y - img_y) / view_scale);
            bool in_canvas = pos.x >= SIDE_W && pos.x < WIN_W && pos.y >= TOP_H && pos.y < WIN_H && mx >= 0 && mx < img.W && my >= 0 && my < img.H;
            
            fill_rectangle(screen, SIDE_W, TOP_H, WIN_W - SIDE_W, WIN_H - TOP_H, 24, 26, 32);
            draw_canvas(img, screen, img_x, img_y, draw_w, draw_h);
            
            if (dragging && ((tool >= 1 && tool <= 5) || tool == 9)) {
                int sx1 = img_x + (int)(x1 * view_scale), sy1 = img_y + (int)(y1 * view_scale);
                int sx2 = img_x + (int)(mx * view_scale), sy2 = img_y + (int)(my * view_scale);

                if (tool == 1) {
                    rectangle(screen, sx1, sy1, sx2, sy2, 255, 255, 0);
                }
                else if (tool == 2) {
                    line(screen, sx1, sy1, sx2, sy2, r, g, b);
                }
                else if (tool == 3) {
                    rectangle(screen, sx1, sy1, sx2, sy2, r, g, b);
                }
                else if (tool == 4) {
                    triangle(screen, sx1, sy1, sx2, sy2, r, g, b);
                }
                else if (tool == 5) {
                    circle(screen, sx1, sy1, sx2, sy2, r, g, b);
                }
                else if (tool == 9) {
                    shape(screen, (int)read_number(poly_sides), sx1, sy1, sx2, sy2, r, g, b);
                }
            }
            if (tool == 6) {
                if (dragging && arc_clicks == 0) {
                    line(screen, img_x + (int)(x1 * view_scale), img_y + (int)(y1 * view_scale),
                        img_x + (int)(mx * view_scale), img_y + (int)(my * view_scale), r, g, b);
                }
                else if (arc_clicks == 1) {
                    arc(screen, img_x + (int)(x1 * view_scale), img_y + (int)(y1 * view_scale),
                        img_x + (int)(mx * view_scale), img_y + (int)(my * view_scale),
                        img_x + (int)(x3 * view_scale), img_y + (int)(y3 * view_scale), r, g, b);
                }
            }

            fill_rectangle(screen, 0, TOP_H, SIDE_W, WIN_H - TOP_H, 36, 40, 48);
            fill_rectangle(screen, SIDE_W, TOP_H, 1, WIN_H - TOP_H, 65, 72, 86);
            fill_rectangle(screen, 0, 0, WIN_W, TOP_H, 36, 40, 48);
            fill_rectangle(screen, 0, TOP_H, WIN_W, 1, 65, 72, 86);
            
            bool clicked = is_mouse_left_pressed();
            bool typing = text_box.active || (dialog_mode != 0);

            if (tool == 0 || (tool >= 2 && tool <= 9)) {
                if (draw_color(screen, 675, 5, 22, 18, 0, 0, 0, pos, clicked, r == 0 && g == 0 && b == 0)) {
                    r = 0; g = 0; b = 0;
                }
                if (draw_color(screen, 700, 5, 22, 18, 80, 80, 80, pos, clicked, r == 80 && g == 80 && b == 80)) {
                    r = 80; g = 80; b = 80;
                }
                if (draw_color(screen, 725, 5, 22, 18, 170, 170, 170, pos, clicked, r == 170 && g == 170 && b == 170)) {
                    r = 170; g = 170; b = 170;
                }
                if (draw_color(screen, 750, 5, 22, 18, 255, 255, 255, pos, clicked, r == 255 && g == 255 && b == 255)) {
                    r = 255; g = 255; b = 255;
                }
                if (draw_color(screen, 775, 5, 22, 18, 120, 70, 30, pos, clicked, r == 120 && g == 70 && b == 30)) {
                    r = 120; g = 70; b = 30;
                }
                if (draw_color(screen, 800, 5, 22, 18, 20, 40, 120, pos, clicked, r == 20 && g == 40 && b == 120)) {
                    r = 20; g = 40; b = 120;
                }
                if (draw_color(screen, 825, 5, 22, 18, 65, 72, 86, pos, clicked, r == 65 && g == 72 && b == 86)) {
                    r = 65; g = 72; b = 86;
                }
                if (draw_color(screen, 850, 5, 22, 18, 130, 20, 40, pos, clicked, r == 130 && g == 20 && b == 40)) {
                    r = 130; g = 20; b = 40;
                }

                if (draw_color(screen, 675, 26, 22, 18, 220, 40, 40, pos, clicked, r == 220 && g == 40 && b == 40)) {
                    r = 220; g = 40; b = 40;
                }
                if (draw_color(screen, 700, 26, 22, 18, 245, 130, 32, pos, clicked, r == 245 && g == 130 && b == 32)) {
                    r = 245; g = 130; b = 32;
                }
                if (draw_color(screen, 725, 26, 22, 18, 255, 220, 0, pos, clicked, r == 255 && g == 220 && b == 0)) {
                    r = 255; g = 220; b = 0;
                }
                if (draw_color(screen, 750, 26, 22, 18, 40, 180, 60, pos, clicked, r == 40 && g == 180 && b == 60)) {
                    r = 40; g = 180; b = 60;
                }
                if (draw_color(screen, 775, 26, 22, 18, 0, 200, 220, pos, clicked, r == 0 && g == 200 && b == 220)) {
                    r = 0; g = 200; b = 220;
                }
                if (draw_color(screen, 800, 26, 22, 18, 30, 120, 220, pos, clicked, r == 30 && g == 120 && b == 220)) {
                    r = 30; g = 120; b = 220;
                }
                if (draw_color(screen, 825, 26, 22, 18, 140, 60, 200, pos, clicked, r == 140 && g == 60 && b == 200)) {
                    r = 140; g = 60; b = 200;
                }
                if (draw_color(screen, 850, 26, 22, 18, 240, 100, 170, pos, clicked, r == 240 && g == 100 && b == 170)) {
                    r = 240; g = 100; b = 170;
                }
            }

            // is_key_pressed: true only ONCE per key press
            if (!typing && is_key_pressed('Q')) {
                close_display();   // display() returns false next time, so the loop ends
            }

            if (draw_button(screen, btn_brush, pos, clicked, tool == 0)) {
                tool = 0;
            }
            if (draw_button(screen, btn_crop, pos, clicked, tool == 1) || (!typing && is_key_pressed('C'))) {
                tool = 1;
            }
            if (draw_button(screen, btn_line, pos, clicked, tool == 2) || (!typing && is_key_pressed('I'))) {
                tool = 2;
            }
            if (draw_button(screen, btn_rect, pos, clicked, tool == 3) || (!typing && is_key_pressed('W'))) {
                tool = 3;
            }
            if (draw_button(screen, btn_tri, pos, clicked, tool == 4) || (!typing && is_key_pressed('V'))) {
                tool = 4;
            }
            if (draw_button(screen, btn_circ, pos, clicked, tool == 5) || (!typing && is_key_pressed('O'))) {
                tool = 5;
            }
            if (draw_button(screen, btn_arc, pos, clicked, tool == 6) || (!typing && is_key_pressed('A'))) {
                tool = 6;
                arc_clicks = 0;
            }
            update_and_draw_input(screen, text_box, pos, clicked);
            if (draw_button(screen, btn_text, pos, clicked, tool == 7) || (!typing && is_key_pressed('N'))) {
                tool = 7;
            }
            if (draw_button(screen, btn_fill, pos, clicked, tool == 8) || (!typing && is_key_pressed('P'))) {
                tool = 8;
            }
            update_and_draw_input(screen, poly_sides, pos, clicked);
            if (draw_button(screen, btn_poly, pos, clicked, tool == 9) || (!typing && is_key_pressed('E'))) {
                tool = 9;
            }

            if (dialog_mode == 0 && in_canvas && clicked) {
                if (tool == 0) {
                    save_undo(img);
                }
                else if ((tool >= 1 && tool <= 5) || tool == 9) {
                    x1 = mx;
                    y1 = my;
                    dragging = true;
                }
                else if (tool == 6) {
                    if (arc_clicks == 0) {
                        x1 = mx;
                        y1 = my;
                        dragging = true;
                    }
                    else if (arc_clicks == 1) {
                        x2 = mx;
                        y2 = my;
                        save_undo(img);
                        arc(img, x1, y1, x2, y2, x3, y3, r, g, b);
                        arc_clicks = 0;
                    }
                }
                else if (tool == 7) {
                    if (text_box.len > 0) {
                        save_undo(img);
                        if (!text(img, mx, my, text_box.input, 3, r, g, b)) {
                            pop_undo();
                            show_error(status_msg, status_timer, "Invalid text size");
                        }
                    }
                }
                else if (tool == 8) {
                    save_undo(img);
                    fill(img, mx, my, r, g, b);
                }
            }

            // is_mouse_left_down: true in EVERY frame while the button is held
            if (dialog_mode == 0 && tool == 0 && in_canvas && is_mouse_left_down()) {
                if (last_x < 0) {
                    last_x = mx;
                    last_y = my;
                }
                int dy = -2;
                while (dy <= 2) {
                    int dx = -2;
                    while (dx <= 2) {
                        line(img, last_x + dx, last_y + dy, mx + dx, my + dy, r, g, b);
                        dx++;
                    }
                    dy++;
                }
                last_x = mx;
                last_y = my;
            }
            else {
                last_x = -1;
            }
            
            if (dragging && !is_mouse_left_down()) {
                x2 = mx;
                y2 = my;
                dragging = false;

                if (tool == 1) {
                    save_undo(img);
                    if (!crop(img, x1, y1, x2, y2)) {
                        pop_undo();
                        show_error(status_msg, status_timer, "Invalid crop area");
                    }
                    write_number(stretch_x, img.W);
                    write_number(stretch_y, img.H);
                }
                else if (tool == 2) {
                    save_undo(img);
                    line(img, x1, y1, x2, y2, r, g, b);
                }
                else if (tool == 3) {
                    save_undo(img);
                    rectangle(img, x1, y1, x2, y2, r, g, b);
                }
                else if (tool == 4) {
                    save_undo(img);
                    triangle(img, x1, y1, x2, y2, r, g, b);
                }
                else if (tool == 5) {
                    save_undo(img);
                    circle(img, x1, y1, x2, y2, r, g, b);
                }
                else if (tool == 6) {
                    x3 = mx;
                    y3 = my;
                    arc_clicks = 1;
                }
                else if (tool == 9) {
                    save_undo(img);
                    int err = shape(img, (int)read_number(poly_sides), x1, y1, x2, y2, r, g, b);
                    if (err == 1) {
                        pop_undo();
                        show_error(status_msg, status_timer, "Need at least 3 sides");
                    }
                    else if (err == 2) {
                        pop_undo();
                        show_error(status_msg, status_timer, "Shape too small");
                    }
                }
            }

            bool just_opened = false;
            if (draw_button(screen, btn_load, pos, clicked, false) || (!typing && is_key_pressed('L'))) {
                dialog_mode = 1;
                file_box.active = true;
                just_opened = true;
            }
            if (draw_button(screen, btn_save, pos, clicked, false) || (!typing && is_key_pressed('S'))) {
                dialog_mode = 2;
                file_box.active = true;
                just_opened = true;
            }

            if (draw_button(screen, btn_undo, pos, clicked, false) || (!typing && is_key_down(341) && is_key_pressed('Z'))) {
                if (!undo(img)) {
                    show_error(status_msg, status_timer, "Nothing to undo");
                }
                write_number(stretch_x, img.W);
                write_number(stretch_y, img.H);
            }
            if (draw_button(screen, btn_redo, pos, clicked, false) || (!typing && is_key_down(341) && is_key_pressed('Y'))) {
                if (!redo(img)) {
                    show_error(status_msg, status_timer, "Nothing to redo");
                }
                write_number(stretch_x, img.W);
                write_number(stretch_y, img.H);
            }

            if (draw_button(screen, btn_red, pos, clicked, false) || (!typing && is_key_pressed('R'))) {
                save_undo(img);
                red(img);
            }
            if (draw_button(screen, btn_grey, pos, clicked, false) || (!typing && is_key_pressed('G'))) {
                save_undo(img);
                grey(img);
            }
            
            text(screen, 32,  100, (char*)"R", 2, 200, 205, 215);
            text(screen, 86,  100, (char*)"G", 2, 200, 205, 215);
            text(screen, 140, 100, (char*)"B", 2, 200, 205, 215);
            update_and_draw_input(screen, tint_r, pos, clicked);
            update_and_draw_input(screen, tint_g, pos, clicked);
            update_and_draw_input(screen, tint_b, pos, clicked);
            if (draw_button(screen, btn_tint, pos, clicked, false) || (!typing && is_key_pressed('T'))) {
                save_undo(img);
                tint(img, (int)read_number(tint_r), (int)read_number(tint_g), (int)read_number(tint_b));
            }

            text(screen, 46,  196, (char*)"X", 2, 200, 205, 215);
            text(screen, 126,  196, (char*)"Y", 2, 200, 205, 215);
            update_and_draw_input(screen, stretch_x, pos, clicked);
            update_and_draw_input(screen, stretch_y, pos, clicked);
            if (draw_button(screen, btn_stretch, pos, clicked, false) || (!typing && is_key_pressed('X'))) {
                save_undo(img);
                if (!stretch(img, (int)read_number(stretch_x), (int)read_number(stretch_y))) {
                    pop_undo();
                    show_error(status_msg, status_timer, "Invalid size 1-1000");
                }
                x1 = 0; y1 = 0; x2 = img.W - 1; y2 = img.H - 1, x3 = 0, y3 = 0;
            }
        
            update_and_draw_input(screen, scale_fact, pos, clicked);
            if (draw_button(screen, btn_scale, pos, clicked, false) || (!typing && is_key_pressed('K'))){
                save_undo(img);
                if (!scale(img, read_number(scale_fact))) {
                    pop_undo();
                    show_error(status_msg, status_timer, "Invalid scale factor");
                }
                x1 = 0; y1 = 0; x2 = img.W - 1; y2 = img.H - 1, x3 = 0, y3 = 0;
                write_number(stretch_x, img.W);
                write_number(stretch_y, img.H);
            }
            if (draw_button(screen, btn_mirror, pos, clicked, false) || (!typing && is_key_pressed('M'))) {
                save_undo(img);
                mirror(img);
            }

            if (draw_button(screen, btn_border, pos, clicked, false) || (!typing && is_key_pressed('B'))){
                save_undo(img);
                border(img, r, g, b);
            }
            if (draw_button(screen, btn_frame, pos, clicked, false) || (!typing && is_key_pressed('F'))){
                save_undo(img);
                if (!frame(img, r, g, b)) {
                    pop_undo();
                    show_error(status_msg, status_timer, "Image over 1000x1000");
                }
                x1 = 0; y1 = 0; x2 = img.W - 1; y2 = img.H - 1, x3 = 0, y3 = 0;
                write_number(stretch_x, img.W);
                write_number(stretch_y, img.H);
            }

            if (dialog_mode != 0) {
                fill_rectangle(screen, 280, 250, 340, 145, 36, 40, 48);
                fill_rectangle(screen, 280, 250, 340, 2, 46, 98, 168);
                fill_rectangle(screen, 280, 393, 340, 2, 46, 98, 168);
                fill_rectangle(screen, 280, 250, 2, 145, 46, 98, 168);
                fill_rectangle(screen, 618, 250, 2, 145, 46, 98, 168);

                if (dialog_mode == 1) {
                    text(screen, 310, 268, (char*)"Load BMP File:", 2, 230, 234, 240);
                } 
                else {
                    text(screen, 310, 268, (char*)"Save BMP File:", 2, 230, 234, 240);
                }

                if (!just_opened) {
                    update_and_draw_input(screen, file_box, pos, clicked);
                }

                if (draw_button(screen, btn_dlg_ok, pos, clicked, false) || is_key_pressed(257)) {
                    if (file_box.len > 0) {
                        if (dialog_mode == 1) {
                            save_undo(img);
                            int err = load_bmp(file_box.input, img);
                            if (err == 1) {
                                pop_undo();
                                show_error(status_msg, status_timer, "File not found");
                            }
                            else if (err == 2) {
                                pop_undo();
                                show_error(status_msg, status_timer, "Not a valid BMP");
                            }
                            else if (err == 3) {
                                pop_undo();
                                show_error(status_msg, status_timer, "Image over 1000x1000");
                            }
                            else {
                                x1 = 0; y1 = 0; x2 = img.W - 1; y2 = img.H - 1; x3 = 0; y3 = 0;
                                write_number(stretch_x, img.W);
                                write_number(stretch_y, img.H);
                            }
                        } 
                        else {
                            if (!save_bmp(file_box.input, img)) {
                                show_error(status_msg, status_timer, "Save failed");
                            }
                        }
                    }
                    dialog_mode = 0;
                    file_box.active = false;
                }
                if (draw_button(screen, btn_dlg_cancel, pos, clicked, false) || is_key_pressed(256)) {
                    dialog_mode = 0;
                    file_box.active = false;
                }
            }

            if (draw_button(screen, btn_help, pos, clicked, show_help) || (!typing && is_key_pressed('H'))) {
                show_help = !show_help;
            }

            if (show_help) {
                fill_rectangle(screen, 240, 120, 420, 360, 36, 40, 48);
                fill_rectangle(screen, 240, 120, 420, 2, 46, 98, 168);
                fill_rectangle(screen, 240, 478, 420, 2, 46, 98, 168);
                fill_rectangle(screen, 240, 120, 2, 360, 46, 98, 168);
                fill_rectangle(screen, 658, 120, 2, 360, 46, 98, 168);

                text(screen, 260, 140, (char*)"L-Load  S-Save  Q-Quit", 2, 230, 234, 240);
                text(screen, 260, 170, (char*)"Ctrl+Z Undo  Ctrl+Y Redo", 2, 230, 234, 240);
                text(screen, 260, 200, (char*)"R-Red   G-Grey  T-Tint", 2, 230, 234, 240);
                text(screen, 260, 230, (char*)"X-Stretch  K-Scale  M-Mirror", 2, 230, 234, 240);
                text(screen, 260, 260, (char*)"B-Border  F-Frame  C-Crop", 2, 230, 234, 240);
                text(screen, 260, 290, (char*)"I-Line  W-Rect  V-Tri", 2, 230, 234, 240);
                text(screen, 260, 320, (char*)"O-Circ  A-Arc   E-Poly", 2, 230, 234, 240);
                text(screen, 260, 350, (char*)"N-Text  P-Fill  H-Help", 2, 230, 234, 240);
                text(screen, 260, 420, (char*)"Press H or click H to close", 2, 170, 170, 170);
            }

            if (status_timer > 0) {
                fill_rectangle(screen, 200, 610, 320, 28, 160, 40, 40);
                text(screen, 212, 616, status_msg, 2, 255, 255, 255);
                status_timer--;
            }
        }

        return 0; 
    }


    /*
    Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
    g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
    ./paint_app.exe

    Build and run on macOS:
    g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
    ./paint_app

    Build and run on Linux:
    g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    ./paint_app
    */