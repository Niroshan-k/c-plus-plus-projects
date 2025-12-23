#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <cmath>

struct Game {
	SDL_Window* window;
	SDL_Renderer* renderer;
	bool isRunning;
};

struct Planet {
    SDL_Texture* texture;
    SDL_FRect rect;      // The box (position/size)
    float angle;         // Current position in orbit
    float speed;         // How fast it moves
    float orbitRadius;   // Distance from Sun
};

int main(int argc, char* argv[]) {
    Game mygame;
    Planet sun;
    Planet earth;
    Planet venus;

    SDL_Init(SDL_INIT_VIDEO);

    float sunRotation = 0.0f;
    float rotationSpeed = 0.00005f; // Adjust for speed

    mygame.window = SDL_CreateWindow("Solar System", 800, 800, 0);
    mygame.renderer = SDL_CreateRenderer(mygame.window, NULL);
    mygame.isRunning = true;
    
    sun.texture = IMG_LoadTexture(mygame.renderer, "Images/sun.png");
    earth.texture = IMG_LoadTexture(mygame.renderer, "Images/earth.png");
    venus.texture = IMG_LoadTexture(mygame.renderer, "Images/earth.png");

    sun.rect.h = 100; sun.rect.w = 100; 
    sun.rect.x = (800 / 2) - (sun.rect.w / 2); 
    sun.rect.y = (800 / 2) - (sun.rect.h / 2);

    earth.rect.h = 80; earth.rect.w = 80;
    earth.rect.x = (sun.rect.x - (earth.rect.w / 2)) + 200;
    earth.rect.y = sun.rect.y;
    earth.angle = 0.0f;
    earth.speed = 0.000003f;
    earth.orbitRadius = 250.0f;

    venus.rect.h = 60; venus.rect.w = 60;
    venus.rect.x = (sun.rect.x - (venus.rect.w / 2)) + 50;
    venus.rect.y = sun.rect.y;
    venus.angle = 0.0f;
    venus.speed = 0.000002f;
    venus.orbitRadius = 150.0f;

    if (mygame.window == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return 1;
    }
    if (!mygame.renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Renderer error: %s\n", SDL_GetError());
        return 1;
    }
    if (!sun.texture) {
        SDL_Log("Failed to load texture: %s", SDL_GetError());
    }
    if (!earth.texture) {
        SDL_Log("Failed to load texture: %s", SDL_GetError());
    }
    if (!venus.texture) {
        SDL_Log("Failed to load texture: %s", SDL_GetError());
    }

    while (mygame.isRunning) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                mygame.isRunning = false;
            }
        }

        float sunCenterX = sun.rect.x + (sun.rect.w / 2);
        float sunCenterY = sun.rect.y + (sun.rect.h / 2);

        earth.angle += earth.speed;
        earth.rect.x = sunCenterX + (cos(earth.angle) * earth.orbitRadius) - (earth.rect.w / 2);
        earth.rect.y = sunCenterY + (sin(earth.angle) * earth.orbitRadius) - (earth.rect.h / 2);
        venus.angle += venus.speed;
        venus.rect.x = sunCenterX + (cos(venus.angle) * venus.orbitRadius) - (venus.rect.w / 2);
        venus.rect.y = sunCenterY + (sin(venus.angle) * venus.orbitRadius) - (venus.rect.h / 2);

        sunRotation += rotationSpeed;
        if (sunRotation >= 360.0f) sunRotation -= 360.0f;

        //Clear Screen (Background color: Black)
        SDL_SetRenderDrawColor(mygame.renderer, 0, 0, 0, 255);
        SDL_RenderClear(mygame.renderer);

        SDL_RenderTexture(mygame.renderer, earth.texture, NULL, &earth.rect);
        SDL_RenderTexture(mygame.renderer, venus.texture, NULL, &venus.rect);
        //sun rotate
        SDL_RenderTextureRotated(mygame.renderer, sun.texture, NULL, &sun.rect, sunRotation, NULL, SDL_FLIP_NONE);

        // 4. Show on screen
        SDL_RenderPresent(mygame.renderer);
    }
    SDL_DestroyRenderer(mygame.renderer);
    SDL_DestroyTexture(sun.texture);
    SDL_DestroyTexture(earth.texture);
    SDL_DestroyTexture(venus.texture);
    SDL_DestroyWindow(mygame.window);
    // Clean up
    SDL_Quit();
    return 0;
}