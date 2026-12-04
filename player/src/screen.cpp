#include "screen.hh"

#include <cstdio>
#include <SDL2/SDL.h>

int screen_open(Screen & s, int w, int h)
{
    SDL_Init(SDL_INIT_VIDEO);
    s.window   = SDL_CreateWindow("player", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_RESIZABLE);
    s.renderer = SDL_CreateRenderer(s.window, -1, 0);
    // RGB24 = 3 octets R,G,B par pixel, comme notre buffer rgb (conversion A.5 faite par nous)
    s.texture  = SDL_CreateTexture(s.renderer, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, w, h);
    s.w = w;

    if (s.texture == NULL)
    { 
        fprintf(stderr, "SDL: %s\n", SDL_GetError());
        return -1;
    }

    return 0;
}

bool screen_show(Screen & s, const std::vector<uint8_t> & rgb)
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
        if (e.type == SDL_QUIT || e.type == SDL_KEYDOWN)   // fermer ou n'importe quelle touche
            return false;

    SDL_UpdateTexture(s.texture, NULL, rgb.data(), s.w * 3);   // pitch = octets par ligne
    SDL_RenderCopy(s.renderer, s.texture, NULL, NULL);
    SDL_RenderPresent(s.renderer);
    return true;
}

void screen_wait_until(double deadline_ms)
{
    double now = SDL_GetTicks();
    if (deadline_ms > now)
        SDL_Delay((Uint32)(deadline_ms - now));
}

void screen_wait(int ms)
{
    SDL_Delay(ms);
}

void screen_close(Screen & s)
{
    SDL_DestroyTexture(s.texture);
    SDL_DestroyRenderer(s.renderer);
    SDL_DestroyWindow(s.window);
    SDL_Quit();
}
