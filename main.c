#include <SDL2/SDL.h>
#include <math.h>

typedef struct {
    float x, y, z;
} Vec3;

#define MAX_FACE_VERTS 4

typedef struct {
    int indices[MAX_FACE_VERTS];
    int count;
} Face;

Vec3 vertices[] = {
    {  0.25f,  0.25f,  0.25f},
    { -0.25f,  0.25f,  0.25f},
    { -0.25f, -0.25f,  0.25f},
    {  0.25f, -0.25f,  0.25f},

    {  0.25f,  0.25f, -0.25f},
    { -0.25f,  0.25f, -0.25f},
    { -0.25f, -0.25f, -0.25f},
    {  0.25f, -0.25f, -0.25f},
};

Face faces[] = {
    {{0, 1, 2, 3}, 4},
    {{4, 5, 6, 7}, 4},
    {{0, 4}, 2},
    {{1, 5}, 2},
    {{2, 6}, 2},
    {{3, 7}, 2},
};

Vec3 rotate_y(Vec3 v, float angle) {
    float c = cosf(angle);
    float s = sinf(angle);

    return (Vec3){
        v.x * c - v.z * s,
        v.y,
        v.x * s + v.z * c
    };
}

Vec3 rotate_x(Vec3 v, float angle) {
    float c = cosf(angle);
    float s = sinf(angle);

    return (Vec3){
        v.x,
        v.y * c - v.z * s,
        v.y * s + v.z * c
    };
}

int main(void) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Cube",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800, 600,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;
    SDL_Event e;

    float angle = 0.0f;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;
        }

	angle += 0.01f;

        SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);

        for (int f = 0; f < 6; f++) {
            Face face = faces[f];

            for (int i = 0; i < face.count; i++) {
                int a = face.indices[i];
                int b = face.indices[(i + 1) % face.count];

		Vec3 va = rotate_x(rotate_y(vertices[a], angle), angle * 0.7f);
		Vec3 vb = rotate_x(rotate_y(vertices[b], angle), angle * 0.7f);


                int x0 = (int)(va.x * 400 + 400);
                int y0 = (int)(-va.y * 400 + 300);
                int x1 = (int)(vb.x * 400 + 400);
                int y1 = (int)(-vb.y * 400 + 300);

                SDL_RenderDrawLine(renderer, x0, y0, x1, y1);
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

