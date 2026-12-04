#pragma once

#include <cstdio>
#include <cstdint>
#include <string>
#include <vector>

struct Frame {
    int w; // width of y
    int cw; // width of u / v
    int h; // height of pgm
    int yh; // height of y
    int ch; // height of u / v
    std::vector<uint8_t> Y; // 720 * 480
    std::vector<uint8_t> U; // 360 * 240
    std::vector<uint8_t> V; // 360 * 240
};

int check_pgm(FILE * f, Frame & frame, std::vector<uint8_t> &data);

void storeYUV(Frame & f, const std::vector<uint8_t> & data);

void yuv_to_rgb(const Frame & frame, std::vector<uint8_t> & rgb);

int write_ppm(const Frame & frame, const std::vector<uint8_t> & rgb, std::string outpath);

int converter(FILE * f, Frame & frame, std::vector<uint8_t> & rgb);