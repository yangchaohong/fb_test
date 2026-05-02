// framebuffer.cpp
#include "framebuffer.h"

Framebuffer::Framebuffer() {
    fbfd = open("/dev/fb0", O_RDWR);
    if (fbfd == -1) throw std::runtime_error("Cannot open framebuffer");

    if (ioctl(fbfd, FBIOGET_VSCREENINFO, &var_info) == -1)
        throw std::runtime_error("Cannot get variable screen info");

    if (ioctl(fbfd, FBIOGET_FSCREENINFO, &fix_info) == -1)
        throw std::runtime_error("Cannot get fixed screen info");

    screen_size = fix_info.smem_len;
    fbp = (uint8_t*)mmap(0, screen_size, PROT_READ | PROT_WRITE, MAP_SHARED, fbfd, 0);
    if (fbp == MAP_FAILED) throw std::runtime_error("Failed to mmap framebuffer");

    xres = var_info.xres;
    yres = var_info.yres;
    bpp = var_info.bits_per_pixel;
    line_length = fix_info.line_length;
}

Framebuffer::~Framebuffer() {
    munmap(fbp, screen_size);
    close(fbfd);
}

uint32_t Framebuffer::create_color(uint8_t r, uint8_t g, uint8_t b) {
    return ((r >> (8 - var_info.red.length)) << var_info.red.offset) |
           ((g >> (8 - var_info.green.length)) << var_info.green.offset) |
           ((b >> (8 - var_info.blue.length)) << var_info.blue.offset);
}

void Framebuffer::draw_pixel(int x, int y, uint32_t color) {
    if (x < 0 || x >= xres || y < 0 || y >= yres) return;

    if (bpp == 1) {
        int byte_index = y * line_length + x / 8;
        int bit_index = x % 8;
        if (color)
            fbp[byte_index] |= (1 << bit_index);
        else
            fbp[byte_index] &= ~(1 << bit_index);
    } else {
        unsigned bytes_per_pixel = bpp / 8;
        unsigned char* p = fbp + y * line_length + x * bytes_per_pixel;

        switch (bytes_per_pixel) {
            case 4: *((uint32_t*)p) = color; break;
            case 2: *((uint16_t*)p) = (uint16_t)color; break;
            case 3:
                p[0] = color & 0xFF;         // Blue
                p[1] = (color >> 8) & 0xFF;  // Green
                p[2] = (color >> 16) & 0xFF; // Red
                break;
        }
    }
}     

void Framebuffer::clear_screen(uint32_t color) {
    for (int y = 0; y < yres; y++)
        for (int x = 0; x < xres; x++)
            draw_pixel(x, y, color);
}

void Framebuffer::draw_line(int x1, int y1, int x2, int y2, uint32_t color) {
    int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;

    while (true) {
        draw_pixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void Framebuffer::draw_circle(int xc, int yc, int r, bool filled, uint32_t color) {
    if (filled) {
        for (int y = -r; y <= r; y++)
            for (int x = -r; x <= r; x++)
                if (x*x + y*y <= r*r)
                    draw_pixel(xc + x, yc + y, color);
    } else {
        int x = 0, y = r, d = 3 - 2 * r;
        while (y >= x) {
            for (int i = -1; i <= 1; i += 2)
                for (int j = -1; j <= 1; j += 2) {
                    draw_pixel(xc + x*i, yc + y*j, color);
                    draw_pixel(xc + y*i, yc + x*j, color);
                }
            if (d < 0) d += 4 * x++ + 6;
            else d += 4 * (x++ - y--) + 10;
        }
    }
}

void Framebuffer::draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color) {
    draw_line(x1, y1, x2, y2, color);
    draw_line(x2, y2, x3, y3, color);
    draw_line(x3, y3, x1, y1, color);
}

void Framebuffer::draw_number(int num, int x, int y, uint32_t color) {
    int s = std::min(xres, yres) / 20;
    switch (num) {
        case 1:
            draw_line(x, y-s, x, y+s, color);
            draw_line(x-s/2, y-s, x, y-s+s/4, color);
            break;
        case 2:
            draw_line(x-s, y-s, x+s, y-s, color);
            draw_line(x+s, y-s, x+s, y, color);
            draw_line(x-s, y, x+s, y, color);
            draw_line(x-s, y, x-s, y+s, color);
            draw_line(x-s, y+s, x+s, y+s, color);
            break;
        case 3:
            draw_line(x-s, y-s, x+s, y-s, color);
            draw_line(x+s, y-s, x+s, y+s, color);
            draw_line(x-s, y, x+s, y, color);
            draw_line(x-s, y+s, x+s, y+s, color);
            break;
    }
}

void Framebuffer::draw_vbars(int n, uint32_t color1, uint32_t color2) {
    int bar_width = xres / n;
    int remainder = xres % n;
    int x = 0;
    for (int i = 0; i < n; i++) {
        int w = bar_width + (i < remainder ? 1 : 0);
        for (int dx = 0; dx < w; dx++)
            for (int y = 0; y < yres; y++)
                draw_pixel(x + dx, y, (i % 2) ? color2 : color1);
        x += w;
    }
}
