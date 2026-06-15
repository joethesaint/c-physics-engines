#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "boid.h"

void render_text(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y, SDL_Color color) {
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dstrect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dstrect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void render_text_centered(SDL_Renderer *renderer, TTF_Font *font, const char *text, int y, SDL_Color color) {
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dstrect = {(SCREEN_WIDTH - surface->w) / 2, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &dstrect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void Game_handle_events(Game *game) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            game->quit = 1;
        }
        if (e.type == SDL_KEYDOWN) {
            if (game->state == STATE_MENU) {
                if (e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_SPACE) {
                    game->state = STATE_SIMULATION;
                } else if (e.key.keysym.sym == SDLK_ESCAPE) {
                    game->quit = 1;
                }
            } else if (game->state == STATE_SIMULATION) {
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        game->state = STATE_MENU;
                        break;
                    case SDLK_UP:
                        cohesion_factor += 0.001f;
                        game->cohesion_override_timer = 120; // Override for 2 seconds (60fps)
                        break;
                    case SDLK_DOWN:
                        cohesion_factor -= 0.001f;
                        game->cohesion_override_timer = 120;
                        break;
                    case SDLK_RIGHT:
                        separation_factor += 0.005f;
                        game->separation_override_timer = 120;
                        break;
                    case SDLK_LEFT:
                        separation_factor -= 0.005f;
                        game->separation_override_timer = 120;
                        break;
                    case SDLK_w:
                        game->wind_y -= 0.01f;
                        break;
                    case SDLK_s:
                        game->wind_y += 0.01f;
                        break;
                    case SDLK_a:
                        game->wind_x -= 0.01f;
                        break;
                    case SDLK_d:
                        game->wind_x += 0.01f;
                        break;
                    case SDLK_r: // Reset wind
                        game->wind_x = 0;
                        game->wind_y = 0;
                        break;
                }
            }
        }
    }
}

void Game_render_menu(Game *game) {
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color gray = {150, 150, 150, 255};
    
    render_text_centered(game->renderer, game->font, "BOID SIMULATOR", 150, white);
    render_text_centered(game->renderer, game->font, "Press START [ENTER] to Begin", 300, white);
    render_text_centered(game->renderer, game->font, "Controls:", 400, gray);
    render_text_centered(game->renderer, game->font, "Arrows: Cohesion/Separation", 430, gray);
    render_text_centered(game->renderer, game->font, "WASD: Wind/Current | R: Reset", 460, gray);
    render_text_centered(game->renderer, game->font, "ESC: Back to Menu / Quit", 490, gray);
}

void Game_render_simulation(Game *game) {
    Boid_draw(game->renderer, game->boids);

    char buffer[128];
    SDL_Color white = {255, 255, 255, 255};
    sprintf(buffer, "Cohesion: %.4f (Up/Down)", cohesion_factor);
    render_text(game->renderer, game->font, buffer, 10, 10, white);
    sprintf(buffer, "Separation: %.4f (Left/Right)", separation_factor);
    render_text(game->renderer, game->font, buffer, 10, 30, white);
    sprintf(buffer, "Wind: [%.2f, %.2f] (WASD/R)", game->wind_x, game->wind_y);
    render_text(game->renderer, game->font, buffer, 10, 50, white);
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

    SDL_Window *win = SDL_CreateWindow("Boid Simulation", 100, 100, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (win == NULL) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    Game game;
    game.renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (game.renderer == NULL) {
        SDL_DestroyWindow(win);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    game.font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 24);
    if (game.font == NULL) {
        printf("TTF_OpenFont Error: %s\n", SDL_GetError());
        SDL_DestroyRenderer(game.renderer);
        SDL_DestroyWindow(win);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    srand(time(NULL));
    Boid_init(game.boids);
    game.state = STATE_MENU;
    game.quit = 0;
    game.wind_x = 0;
    game.wind_y = 0;
    game.cohesion_override_timer = 0;
    game.separation_override_timer = 0;

    while (!game.quit) {
        Game_handle_events(&game);

        SDL_SetRenderDrawColor(game.renderer, 0, 0, 0, 255);
        SDL_RenderClear(game.renderer);

        if (game.state == STATE_MENU) {
            Game_render_menu(&game);
        } else {
            Boid_update(&game);
            Game_render_simulation(&game);
        }

        SDL_RenderPresent(game.renderer);
    }

    TTF_CloseFont(game.font);
    SDL_DestroyRenderer(game.renderer);
    SDL_DestroyWindow(win);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
