// framebuffer.h
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdexcept>
#include <cmath>
#include <algorithm>

typedef unsigned uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
class Framebuffer {
public:
    Framebuffer();
    ~Framebuffer();
    void draw_pixel(int x, int y, uint32_t color);
    void clear_screen(uint32_t color);
    void draw_circle(int xc, int yc, int r, bool filled, uint32_t color);
    void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color);
    void draw_number(int num, int x, int y, uint32_t color);
    void draw_vbars(int n, uint32_t color1, uint32_t color2);
    int get_width() const { return xres; }
    int get_height() const { return yres; }
    uint32_t create_color(uint8_t r, uint8_t g, uint8_t b);

private:
    void draw_line(int x1, int y1, int x2, int y2, uint32_t color);

    int fbfd;
    struct fb_var_screeninfo var_info;
    struct fb_fix_screeninfo fix_info;
    uint8_t* fbp;
    size_t screen_size;
    int xres, yres, bpp, line_length;
};
