#include <SDL3/SDL.h>
#include <iostream>
#include <vector>
#include <cstdint>

const int WIDTH = 320;
const int HEIGHT = 200;

std::vector<uint32_t> framebuffer(WIDTH * HEIGHT);


void putPixel(uint32_t x, uint32_t y, uint32_t color) {

    if (x < WIDTH && y < HEIGHT) {

        uint32_t index = y * WIDTH + x;
        framebuffer[index] = color;
    } else {
        std::cout << "Out of bounds!" << std::endl;
    }
    
}

void drawLine(int32_t x1, int32_t x2, int32_t y1, int32_t y2) {
    
    int32_t y = y1;
    int32_t dx = x2 - x1;
    int32_t dy = y2 - y1;
    int32_t decision = 2 * dy - dx;

    for (int32_t x = x1; x <= x2; x++) {

        putPixel(x, y, 0x0000FF00);
        if(decision >= 0) {
            y++;
            decision += 2 * (dy - dx);
        } else {
            decision += 2 * dy;

        }
    }
}


int main() {

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    SDL_Event event;

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "Nostos",
        WIDTH * 2,
        HEIGHT * 2,
        SDL_WINDOW_RESIZABLE
    );

    renderer = SDL_CreateRenderer(window, NULL);
    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_XRGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH, HEIGHT
    );

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    bool running = true;

    while (running) {

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        drawLine(2, 100, 2, 60);
        // for (size_t y = 0; y < 10; y++) {
        //     for (size_t x = 0; x < 10; x++) {
        //         uint32_t index = y * WIDTH + x;
        //         framebuffer[index] = 0x0000FF00;
        //     }
        // }
        

        // copia o conteúdo do framebuffer para o texture
        SDL_UpdateTexture(
            texture,
            NULL,
            framebuffer.data(),
            WIDTH * sizeof(uint32_t) // WIDTH * 4 bytes
        );

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}