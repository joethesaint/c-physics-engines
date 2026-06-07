#include "wave.h"
#include <math.h>

#define WAVE_SPEED 50.0f
#define WAVE_FREQUENCY 0.1f
#define WAVE_AMPLITUDE 1.0f

void init_simulation(WaveSource sources[MAX_SOURCES]) {
    for (int i = 0; i < MAX_SOURCES; i++) {
        sources[i].active = 0;
    }
}

void add_wave_source(WaveSource sources[MAX_SOURCES], int x, int y) {
    for (int i = 0; i < MAX_SOURCES; i++) {
        if (!sources[i].active) {
            sources[i].active = 1;
            sources[i].x = x;
            sources[i].y = y;
            sources[i].amplitude = WAVE_AMPLITUDE;
            sources[i].frequency = WAVE_FREQUENCY;
            sources[i].phase = 0;
            return;
        }
    }
}

void update_grid(WaveSource sources[MAX_SOURCES], float grid[GRID_WIDTH][GRID_HEIGHT], float time) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            float total_height = 0.0f;
            for (int i = 0; i < MAX_SOURCES; i++) {
                if (sources[i].active) {
                    float dx = x - sources[i].x;
                    float dy = y - sources[i].y;
                    float dist = sqrtf(dx * dx + dy * dy);
                    total_height += sources[i].amplitude * sinf(dist * sources[i].frequency - time * WAVE_SPEED);
                }
            }
            grid[x][y] = total_height;
        }
    }
}

void draw_grid(SDL_Renderer *renderer, SDL_Texture *texture, float grid[GRID_WIDTH][GRID_HEIGHT]) {
    Uint32* pixels;
    int pitch;

    SDL_LockTexture(texture, NULL, (void**)&pixels, &pitch);

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            float height = grid[x][y];
            // Clamp height between -1 and 1 for color mapping
            if (height > 1.0f) height = 1.0f;
            if (height < -1.0f) height = -1.0f;

            Uint8 r, g, b;
            if (height > 0) { // Crests
                r = (Uint8)(height * 200);
                g = (Uint8)(height * 200);
                b = (Uint8)(height * 255);
            } else { // Troughs
                r = (Uint8)(-height * 255);
                g = 0;
                b = (Uint8)(-height * 100);
            }
            pixels[y * GRID_WIDTH + x] = (0xFF << 24) | (r << 16) | (g << 8) | b;
        }
    }

    SDL_UnlockTexture(texture);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
}
