#include "particle.h"
#include <math.h>
#include <stdlib.h>

#define GRAVITY_Y 980.0f
#define KERNEL_RADIUS 30.0f
#define STIFFNESS 200.0f
#define REST_DENSITY 1.0f
#define TIME_STEP 0.005f

float pressure_multiplier = 2000.0f;
float viscosity = 0.5f;

void Particle_init(Particle particles[NUM_PARTICLES]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = (float)(rand() % (SCREEN_WIDTH / 2)) + (SCREEN_WIDTH / 4);
        particles[i].y = (float)(rand() % (SCREEN_HEIGHT / 2));
        particles[i].vx = 0;
        particles[i].vy = 0;
    }
}

void Particle_update(Particle particles[NUM_PARTICLES], float dt) {
    // Reset forces, calculate density
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].fx = 0;
        particles[i].fy = GRAVITY_Y;
        particles[i].density = 0;
        for (int j = 0; j < NUM_PARTICLES; j++) {
            float dx = particles[j].x - particles[i].x;
            float dy = particles[j].y - particles[i].y;
            float dist_sq = dx * dx + dy * dy;
            if (dist_sq < KERNEL_RADIUS * KERNEL_RADIUS) {
                float w = (KERNEL_RADIUS * KERNEL_RADIUS - dist_sq) / (KERNEL_RADIUS * KERNEL_RADIUS);
                particles[i].density += w * w * w;
            }
        }
    }

    // Calculate pressure and apply pressure forces
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].pressure = pressure_multiplier * (particles[i].density - REST_DENSITY);
        if (particles[i].pressure < 0) particles[i].pressure = 0;

        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (i == j) continue;
            float dx = particles[j].x - particles[i].x;
            float dy = particles[j].y - particles[i].y;
            float dist_sq = dx * dx + dy * dy;

            if (dist_sq < KERNEL_RADIUS * KERNEL_RADIUS && dist_sq > 1e-6) {
                float dist = sqrtf(dist_sq);
                float w = (KERNEL_RADIUS - dist) / KERNEL_RADIUS;
                float pressure_force = w * (particles[i].pressure + particles[j].pressure) / (2 * particles[j].density + 1e-6);
                particles[i].fx -= pressure_force * dx / dist;
                particles[i].fy -= pressure_force * dy / dist;

                // Viscosity
                float dvx = particles[j].vx - particles[i].vx;
                float dvy = particles[j].vy - particles[i].vy;
                particles[i].fx += viscosity * dvx * w;
                particles[i].fy += viscosity * dvy * w;
            }
        }
    }

    // Integration
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += particles[i].fx * dt;
        particles[i].vy += particles[i].fy * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        // Boundary conditions
        if (particles[i].x < 10) { particles[i].x = 10; particles[i].vx *= -0.5f; }
        if (particles[i].x > SCREEN_WIDTH - 10) { particles[i].x = SCREEN_WIDTH - 10; particles[i].vx *= -0.5f; }
        if (particles[i].y < 10) { particles[i].y = 10; particles[i].vy *= -0.5f; }
        if (particles[i].y > SCREEN_HEIGHT - 10) { particles[i].y = SCREEN_HEIGHT - 10; particles[i].vy *= -0.5f; }
    }
}

void Particle_draw(SDL_Renderer *renderer, Particle particles[NUM_PARTICLES]) {
    SDL_SetRenderDrawColor(renderer, 100, 150, 255, 255);
    for (int i = 0; i < NUM_PARTICLES; i++) {
        SDL_Rect rect = {(int)particles[i].x - 2, (int)particles[i].y - 2, 5, 5};
        SDL_RenderFillRect(renderer, &rect);
    }
}

void Particle_add_force(Particle particles[NUM_PARTICLES], float x, float y, float strength) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        float dx = particles[i].x - x;
        float dy = particles[i].y - y;
        float dist_sq = dx * dx + dy * dy;
        if (dist_sq < 100 * 100) {
            float dist = sqrtf(dist_sq);
            if (dist > 1.0f) {
                particles[i].vx += strength * dx / dist * (100 - dist) / 100.0f;
                particles[i].vy += strength * dy / dist * (100 - dist) / 100.0f;
            }
        }
    }
}
