#ifndef BOID_H
#define BOID_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_BOIDS 500

typedef enum {
    STATE_MENU,
    STATE_SIMULATION
} AppState;

typedef struct {
    float x, y;
    float vx, vy;
    float r, g, b;
} Boid;

typedef struct {
    Boid boids[NUM_BOIDS];
    AppState state;
    SDL_Renderer *renderer;
    TTF_Font *font;
    int quit;
    float wind_x, wind_y; // Environmental force
    int cohesion_override_timer;
    int separation_override_timer;
} Game;

extern float cohesion_factor;
extern float separation_factor;

void Boid_init(Boid boids[NUM_BOIDS]);
void Boid_update(Game *game);
void Boid_draw(SDL_Renderer *renderer, Boid boids[NUM_BOIDS]);
void Boid_draw_ui(Game *game);
void Game_run(Game *game);

#endif // BOID_H
