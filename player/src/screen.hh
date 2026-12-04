#pragma once

#include <cstdint>
#include <vector>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;

struct Screen {
    SDL_Window * window = nullptr;
    SDL_Renderer * renderer = nullptr;
    SDL_Texture * texture = nullptr;
    int w = 0;
};

int screen_open(Screen & s, int w, int h);

bool screen_show(Screen & s, const std::vector<uint8_t> & rgb);

void screen_wait(int ms);

void screen_close(Screen & s);

void screen_wait_until(double deadline_ms);