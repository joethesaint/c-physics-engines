#include "boid.h"
#include <math.h>
#include <stdlib.h>

#define VISUAL_RANGE 75.0f
#define PROTECTED_RANGE 8.0f
#define ALIGNMENT_FACTOR 0.05f
#define TURN_FACTOR 0.2f
#define MAX_SPEED 4.0f
#define MIN_SPEED 2.0f
#define EDGE_MARGIN 50

float cohesion_factor = 0.005f;
float separation_factor = 0.05f;

void Boid_init(Boid boids[NUM_BOIDS]) {
    for (int i = 0; i < NUM_BOIDS; i++) {
        boids[i].x = (float)(rand() % SCREEN_WIDTH);
        boids[i].y = (float)(rand() % SCREEN_HEIGHT);
        boids[i].vx = (float)(rand() % 100) / 50.0f - 1.0f;
        boids[i].vy = (float)(rand() % 100) / 50.0f - 1.0f;
    }
}

static float distance(Boid *a, Boid *b) {
    return sqrtf(powf(a->x - b->x, 2) + powf(a->y - b->y, 2));
}

void Boid_update(Boid boids[NUM_BOIDS]) {
    for (int i = 0; i < NUM_BOIDS; i++) {
        float avg_vx = 0, avg_vy = 0;
        float center_x = 0, center_y = 0;
        float close_dx = 0, close_dy = 0;
        int neighboring_boids = 0;

        for (int j = 0; j < NUM_BOIDS; j++) {
            if (i == j) continue;

            float d = distance(&boids[i], &boids[j]);

            if (d < VISUAL_RANGE) {
                center_x += boids[j].x;
                center_y += boids[j].y;
                avg_vx += boids[j].vx;
                avg_vy += boids[j].vy;
                neighboring_boids++;

                if (d < PROTECTED_RANGE) {
                    close_dx += boids[i].x - boids[j].x;
                    close_dy += boids[i].y - boids[j].y;
                }
            }
        }

        if (neighboring_boids > 0) {
            center_x /= neighboring_boids;
            center_y /= neighboring_boids;
            avg_vx /= neighboring_boids;
            avg_vy /= neighboring_boids;

            boids[i].vx += (center_x - boids[i].x) * cohesion_factor;
            boids[i].vy += (center_y - boids[i].y) * cohesion_factor;

            boids[i].vx += (avg_vx - boids[i].vx) * ALIGNMENT_FACTOR;
            boids[i].vy += (avg_vy - boids[i].vy) * ALIGNMENT_FACTOR;
        }

        boids[i].vx += close_dx * separation_factor;
        boids[i].vy += close_dy * separation_factor;

        if (boids[i].x < EDGE_MARGIN) boids[i].vx += TURN_FACTOR;
        if (boids[i].x > SCREEN_WIDTH - EDGE_MARGIN) boids[i].vx -= TURN_FACTOR;
        if (boids[i].y < EDGE_MARGIN) boids[i].vy += TURN_FACTOR;
        if (boids[i].y > SCREEN_HEIGHT - EDGE_MARGIN) boids[i].vy -= TURN_FACTOR;

        float speed = sqrtf(boids[i].vx * boids[i].vx + boids[i].vy * boids[i].vy);
        if (speed > MAX_SPEED) {
            boids[i].vx = (boids[i].vx / speed) * MAX_SPEED;
            boids[i].vy = (boids[i].vy / speed) * MAX_SPEED;
        }
        if (speed < MIN_SPEED) {
            boids[i].vx = (boids[i].vx / speed) * MIN_SPEED;
            boids[i].vy = (boids[i].vy / speed) * MIN_SPEED;
        }


        boids[i].x += boids[i].vx;
        boids[i].y += boids[i].vy;
    }
}

void Boid_draw(SDL_Renderer *renderer, Boid boids[NUM_BOIDS]) {
    for (int i = 0; i < NUM_BOIDS; i++) {
        float angle = atan2f(boids[i].vy, boids[i].vx);
        SDL_Point points[4];

        points[0].x = (int)(boids[i].x + 10 * cosf(angle));
        points[0].y = (int)(boids[i].y + 10 * sinf(angle));
        points[1].x = (int)(boids[i].x + 5 * cosf(angle + 2.5f));
        points[1].y = (int)(boids[i].y + 5 * sinf(angle + 2.5f));
        points[2].x = (int)(boids[i].x + 5 * cosf(angle - 2.5f));
        points[2].y = (int)(boids[i].y + 5 * sinf(angle - 2.5f));
        points[3] = points[0];

        SDL_RenderDrawLines(renderer, points, 4);
    }
}

void Boid_draw_ui(SDL_Renderer *renderer) {
    // Implemented in main.c
}
