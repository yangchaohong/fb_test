// main.cpp
#include "framebuffer.h"
#include <unistd.h>

int main() {
    try {
        Framebuffer fb;
        int w = fb.get_width(), h = fb.get_height();
        int r = std::min(w, h)/2 - 1;

#ifdef COLOR_VERSION
        uint32_t bg = fb.create_color(0, 0, 0);
        uint32_t white = fb.create_color(255, 255, 255);
        uint32_t red = fb.create_color(255, 0, 0);
        uint32_t green = fb.create_color(0, 255, 0);
        uint32_t blue = fb.create_color(0, 0, 255);
        uint32_t yellow = fb.create_color(255, 255, 0);
#else
        uint32_t bg = fb.create_color(0, 0, 0);
        uint32_t white = fb.create_color(255, 255, 255);
        uint32_t red = white, green = white, blue = white, yellow = white;
#endif

        fb.clear_screen(bg);
        fb.draw_circle(w/2, h/2, r, true, red);
        sleep(3);
        
        fb.clear_screen(bg);
        fb.draw_circle(w/2, h/2, r, false, green);
        sleep(3);

        fb.clear_screen(bg);
        int tr = std::min(w/2, h/2) - 1;
        fb.draw_triangle(w/2, h/2, w/2+tr, h/2, w/2, h/2-tr, blue);
        sleep(3);

        for (int i = 1; i <= 3; i++) {
            fb.clear_screen(bg);
            fb.draw_number(i, w/2, h/2, yellow);
            sleep(1);
        }

        fb.draw_vbars(9, bg, white);
        sleep(3);
    } catch (...) { return 1; }
    return 0;
}
