#ifndef PARTICLE_H
#define PARTICLE_H

#include <SDL2/SDL.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define SCREEN_DEPTH 600
#define NUM_PARTICLES 400

typedef struct {
    float x, y, z;
    float vx, vy, vz;
    float fx, fy, fz; // Forces
    float density;
    float pressure;
} Particle;

extern float pressure_multiplier;
extern float viscosity;

void Particle_init(Particle particles[NUM_PARTICLES]);
void Particle_update(Particle particles[NUM_PARTICLES], float dt);
void Particle_draw(SDL_Renderer *renderer, Particle particles[NUM_PARTICLES]);
void Particle_add_force(Particle particles[NUM_PARTICLES], float mouse_x, float mouse_y, float strength);

#endif // PARTICLE_H