#include "boid.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define VISUAL_RANGE 40.0f
#define PROTECTED_RANGE 8.0f
#define ALIGNMENT_FACTOR 0.05f
#define MAX_SPEED 3.5f
#define MIN_SPEED 1.5f

// Spatial Grid constants
#define GRID_CELL_SIZE (int)VISUAL_RANGE
#define GRID_COLS (SCREEN_WIDTH / GRID_CELL_SIZE + 1)
#define GRID_ROWS (SCREEN_HEIGHT / GRID_CELL_SIZE + 1)
#define NUM_CELLS (GRID_COLS * GRID_ROWS)

float cohesion_factor = 0.005f;
float separation_factor = 0.05f;

void Boid_init(Boid boids[NUM_BOIDS]) {
    for (int i = 0; i < NUM_BOIDS; i++) {
        boids[i].x = (float)(rand() % SCREEN_WIDTH);
        boids[i].y = (float)(rand() % SCREEN_HEIGHT);
        boids[i].vx = (float)(rand() % 100) / 50.0f - 1.0f;
        boids[i].vy = (float)(rand() % 100) / 50.0f - 1.0f;
        boids[i].r = 255;
        boids[i].g = 255;
        boids[i].b = 255;
    }
}

void Boid_update(Game *game) {
    Boid *boids = game->boids;
    
    // Smooth random walk (using a small bias to make it feel more organic)
    static float cohesion_vel = 0.0f;
    static float separation_vel = 0.0f;

    if (game->cohesion_override_timer > 0) {
        game->cohesion_override_timer--;
        cohesion_vel = 0; // Reset momentum if user is controlling
    } else {
        cohesion_vel += ((float)rand() / RAND_MAX - 0.5f) * 0.00001f;
        cohesion_vel *= 0.95f; // Friction
        cohesion_factor += cohesion_vel;
    }

    if (game->separation_override_timer > 0) {
        game->separation_override_timer--;
        separation_vel = 0;
    } else {
        separation_vel += ((float)rand() / RAND_MAX - 0.5f) * 0.0001f;
        separation_vel *= 0.95f; // Friction
        separation_factor += separation_vel;
    }

    // Expanded bounds for "extreme" control
    if (cohesion_factor < 0.000f) cohesion_factor = 0.000f;
    if (cohesion_factor > 0.050f) cohesion_factor = 0.050f;
    if (separation_factor < 0.000f) separation_factor = 0.000f;
    if (separation_factor > 0.300f) separation_factor = 0.300f;

    static Boid next_boids[NUM_BOIDS];
    int grid_head[NUM_CELLS];
    int boid_next[NUM_BOIDS];

    // Initialize grid
    for (int i = 0; i < NUM_CELLS; i++) grid_head[i] = -1;

    // Populate grid
    for (int i = 0; i < NUM_BOIDS; i++) {
        int gx = (int)boids[i].x / GRID_CELL_SIZE;
        int gy = (int)boids[i].y / GRID_CELL_SIZE;
        if (gx < 0) gx = 0; 
        if (gx >= GRID_COLS) gx = GRID_COLS - 1;
        if (gy < 0) gy = 0; 
        if (gy >= GRID_ROWS) gy = GRID_ROWS - 1;
        int cell = gy * GRID_COLS + gx;
        boid_next[i] = grid_head[cell];
        grid_head[cell] = i;
    }

    for (int i = 0; i < NUM_BOIDS; i++) {
        float avg_vx = 0, avg_vy = 0;
        float center_x = 0, center_y = 0;
        float close_dx = 0, close_dy = 0;
        int neighboring_boids = 0;

        int gx = (int)boids[i].x / GRID_CELL_SIZE;
        int gy = (int)boids[i].y / GRID_CELL_SIZE;

        // Check 3x3 neighborhood in the grid
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                int nx = gx + dx;
                int ny = gy + dy;
                if (nx < 0 || nx >= GRID_COLS || ny < 0 || ny >= GRID_ROWS) continue;
                int cell = ny * GRID_COLS + nx;

                for (int j = grid_head[cell]; j != -1; j = boid_next[j]) {
                    if (i == j) continue;

                    float dx_val = boids[j].x - boids[i].x;
                    float dy_val = boids[j].y - boids[i].y;
                    
                    // Toroidal distance (wrapping)
                    if (dx_val > SCREEN_WIDTH / 2) dx_val -= SCREEN_WIDTH;
                    if (dx_val < -SCREEN_WIDTH / 2) dx_val += SCREEN_WIDTH;
                    if (dy_val > SCREEN_HEIGHT / 2) dy_val -= SCREEN_HEIGHT;
                    if (dy_val < -SCREEN_HEIGHT / 2) dy_val += SCREEN_HEIGHT;

                    float d_sq = dx_val * dx_val + dy_val * dy_val;

                    if (d_sq < VISUAL_RANGE * VISUAL_RANGE) {
                        float d = sqrtf(d_sq);
                        center_x += boids[i].x + dx_val;
                        center_y += boids[i].y + dy_val;
                        avg_vx += boids[j].vx;
                        avg_vy += boids[j].vy;
                        neighboring_boids++;

                        if (d < PROTECTED_RANGE) {
                            close_dx -= dx_val;
                            close_dy -= dy_val;
                        }
                    }
                }
            }
        }

        next_boids[i] = boids[i];

        if (neighboring_boids > 0) {
            center_x /= neighboring_boids;
            center_y /= neighboring_boids;
            avg_vx /= neighboring_boids;
            avg_vy /= neighboring_boids;

            next_boids[i].vx += (center_x - boids[i].x) * cohesion_factor;
            next_boids[i].vy += (center_y - boids[i].y) * cohesion_factor;

            next_boids[i].vx += (avg_vx - boids[i].vx) * ALIGNMENT_FACTOR;
            next_boids[i].vy += (avg_vy - boids[i].vy) * ALIGNMENT_FACTOR;
        }

        next_boids[i].vx += close_dx * separation_factor;
        next_boids[i].vy += close_dy * separation_factor;

        // Apply environmental "wind" or "current"
        next_boids[i].vx += game->wind_x;
        next_boids[i].vy += game->wind_y;

        float speed = sqrtf(next_boids[i].vx * next_boids[i].vx + next_boids[i].vy * next_boids[i].vy);
        if (speed > MAX_SPEED) {
            next_boids[i].vx = (next_boids[i].vx / speed) * MAX_SPEED;
            next_boids[i].vy = (next_boids[i].vy / speed) * MAX_SPEED;
        }
        if (speed < MIN_SPEED) {
            next_boids[i].vx = (next_boids[i].vx / speed) * MIN_SPEED;
            next_boids[i].vy = (next_boids[i].vy / speed) * MIN_SPEED;
        }

        next_boids[i].x += next_boids[i].vx;
        next_boids[i].y += next_boids[i].vy;

        // Toroidal screen wrapping
        if (next_boids[i].x < 0) next_boids[i].x += SCREEN_WIDTH;
        if (next_boids[i].x >= SCREEN_WIDTH) next_boids[i].x -= SCREEN_WIDTH;
        if (next_boids[i].y < 0) next_boids[i].y += SCREEN_HEIGHT;
        if (next_boids[i].y >= SCREEN_HEIGHT) next_boids[i].y -= SCREEN_HEIGHT;

        // Artistic coloring based on speed and neighborhood density
        float speed_ratio = (speed - MIN_SPEED) / (MAX_SPEED - MIN_SPEED);
        next_boids[i].r = 100 + 155 * speed_ratio;
        next_boids[i].g = 150 + 105 * (1.0f - speed_ratio);
        next_boids[i].b = 180 + 75 * (neighboring_boids / 10.0f);
        if (next_boids[i].b > 255) next_boids[i].b = 255;
    }

    memcpy(boids, next_boids, sizeof(Boid) * NUM_BOIDS);
}

void Boid_draw(SDL_Renderer *renderer, Boid boids[NUM_BOIDS]) {
    for (int i = 0; i < NUM_BOIDS; i++) {
        SDL_SetRenderDrawColor(renderer, (Uint8)boids[i].r, (Uint8)boids[i].g, (Uint8)boids[i].b, 255);
        
        float angle = atan2f(boids[i].vy, boids[i].vx);
        SDL_Point points[4];

        // Slightly more elegant, smaller boids for higher counts
        points[0].x = (int)(boids[i].x + 6 * cosf(angle));
        points[0].y = (int)(boids[i].y + 6 * sinf(angle));
        points[1].x = (int)(boids[i].x + 4 * cosf(angle + 2.4f));
        points[1].y = (int)(boids[i].y + 4 * sinf(angle + 2.4f));
        points[2].x = (int)(boids[i].x + 4 * cosf(angle - 2.4f));
        points[2].y = (int)(boids[i].y + 4 * sinf(angle - 2.4f));
        points[3] = points[0];

        SDL_RenderDrawLines(renderer, points, 4);
    }
}
