#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "particle.h"

void render_text(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y) {
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dstrect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dstrect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    if (TTF_Init() == -1) {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *win = SDL_CreateWindow("Fluid Simulation", 100, 100, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (win == NULL) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (ren == NULL) {
        SDL_DestroyWindow(win);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    TTF_Font *font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 16);
    if (font == NULL) {
        printf("TTF_OpenFont Error: %s\n", TTF_GetError());
        SDL_DestroyRenderer(ren);
        SDL_DestroyWindow(win);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    Particle_init(particles);

    SDL_Event e;
    int quit = 0;
    int mouse_down = 0;
    int mouse_x, mouse_y;

    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = 1;
            }
            if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_UP:
                        viscosity += 0.1f;
                        break;
                    case SDLK_DOWN:
                        viscosity -= 0.1f;
                        if (viscosity < 0) viscosity = 0;
                        break;
                    case SDLK_RIGHT:
                        pressure_multiplier += 100.0f;
                        break;
                    case SDLK_LEFT:
                        pressure_multiplier -= 100.0f;
                        if (pressure_multiplier < 0) pressure_multiplier = 0;
                        break;
                }
            }
            if (e.type == SDL_MOUSEBUTTONDOWN) {
                mouse_down = 1;
            }
            if (e.type == SDL_MOUSEBUTTONUP) {
                mouse_down = 0;
            }
            if (e.type == SDL_MOUSEMOTION) {
                SDL_GetMouseState(&mouse_x, &mouse_y);
            }
        }

        if (mouse_down) {
            Particle_add_force(particles, (float)mouse_x, (float)mouse_y, 5.0f);
        }

        Particle_update(particles, 0.016f);

        SDL_SetRenderDrawColor(ren, 10, 10, 20, 255);
        SDL_RenderClear(ren);

        Particle_draw(ren, particles);

        char buffer[128];
        sprintf(buffer, "Pressure: %.0f (Left/Right)", pressure_multiplier);
        render_text(ren, font, buffer, 10, 10);
        sprintf(buffer, "Viscosity: %.2f (Up/Down)", viscosity);
        render_text(ren, font, buffer, 10, 30);

        SDL_RenderPresent(ren);
    }

    TTF_CloseFont(font);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
