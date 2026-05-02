# Makefile
#CC = g++
CC = armv7l-linux-musleabihf-g++
CFLAGS = -Wall -Wextra -std=c++11

all: fb_test_bw fb_test_color

fb_test_bw: main.cpp framebuffer.cpp
	$(CC) $(CFLAGS) -o $@ $^

fb_test_color: main.cpp framebuffer.cpp
	$(CC) $(CFLAGS) -DCOLOR_VERSION -o $@ $^

clean:
	rm -f fb_test_bw fb_test_color
