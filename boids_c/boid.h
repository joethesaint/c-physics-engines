#ifndef BOID_H
#define BOID_H

#include <SDL2/SDL.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_BOIDS 100

typedef struct {
    float x, y;
    float vx, vy;
} Boid;

extern float cohesion_factor;
extern float separation_factor;

void Boid_init(Boid boids[NUM_BOIDS]);
void Boid_update(Boid boids[NUM_BOIDS]);
void Boid_draw(SDL_Renderer *renderer, Boid boids[NUM_BOIDS]);
void Boid_draw_ui(SDL_Renderer *renderer);

#endif // BOID_H
