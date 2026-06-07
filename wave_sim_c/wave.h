#ifndef WAVE_H
#define WAVE_H

#include <SDL2/SDL.h>

// The simulation grid will be smaller than the screen for performance
#define GRID_WIDTH 400
#define GRID_HEIGHT 300
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define MAX_SOURCES 10

typedef struct {
    int x, y;
    float amplitude;
    float frequency;
    float phase;
    int active;
} WaveSource;

// We don't need a GridPoint struct, we can use a simple float array for the heights.

void init_simulation(WaveSource sources[MAX_SOURCES]);
void add_wave_source(WaveSource sources[MAX_SOURCES], int x, int y);
void update_grid(WaveSource sources[MAX_SOURCES], float grid[GRID_WIDTH][GRID_HEIGHT], float time);
void draw_grid(SDL_Renderer *renderer, SDL_Texture *texture, float grid[GRID_WIDTH][GRID_HEIGHT]);

#endif // WAVE_H
