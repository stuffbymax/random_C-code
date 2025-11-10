#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

// Game constants definition
#define WINDOW_WIDTH 400
#define WINDOW_HEIGHT 600
#define PLAYER_WIDTH 50
#define PLAYER_HEIGHT 100
#define OBSTACLE_WIDTH 50
#define OBSTACLE_HEIGHT 100
#define MAX_OBSTACLES 10

// main function to run the game loop and handle game logic and rendering 
int main() {
    // Initialize random seed
    srand(time(NULL));
    // Initialize SDL and TTF
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    // Create window and renderer
    SDL_Window *window = SDL_CreateWindow("not car game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, 0);
        // Create renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        // Load font
    TTF_Font* font = TTF_OpenFont("/usr/share/fonts/liberation/LiberationSans-Regular.ttf", 24);
    SDL_Color white = {255, 255, 255, 255};
        // Initialize player rectangle
    SDL_Rect player = {WINDOW_WIDTH/2 - PLAYER_WIDTH/2, WINDOW_HEIGHT - PLAYER_HEIGHT - 10, PLAYER_WIDTH, PLAYER_HEIGHT};
        // Initialize obstacles
    SDL_Rect obstacles[MAX_OBSTACLES];
    int obstacleSpeeds[MAX_OBSTACLES];
        // Game variables
    int numObstacles = 1; // start with 1 car
    int level = 1; // current game level
    int frameCount = 0; // frame counter

    // Initialize obstacles
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        // Set initial position and speed
        obstacles[i].w = OBSTACLE_WIDTH;
        // Set height
        obstacles[i].h = OBSTACLE_HEIGHT;
        // Random x position
        obstacles[i].x = rand() % (WINDOW_WIDTH - OBSTACLE_WIDTH);
            // Start above the window
        obstacles[i].y = -(rand() % WINDOW_HEIGHT);
        // Set initial speed
        obstacleSpeeds[i] = 3 + rand() % 3;
    }
    // Game loop
    bool running = true;
    // Event variable
    SDL_Event event;
    while (running) {
        frameCount++;

        // Event handling
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_LEFT && player.x > 0) player.x -= 100;
                if (event.key.keysym.sym == SDLK_RIGHT && player.x < WINDOW_WIDTH - PLAYER_WIDTH) player.x += 100;
            }
        }

        // Move obstacles & check collision
        for (int i = 0; i < numObstacles; i++) {
            obstacles[i].y += obstacleSpeeds[i];
            if (obstacles[i].y > WINDOW_HEIGHT) {
                obstacles[i].y = -OBSTACLE_HEIGHT;
                obstacles[i].x = rand() % (WINDOW_WIDTH - OBSTACLE_WIDTH);
            }
            if (SDL_HasIntersection(&player, &obstacles[i])) {
                running = false; // collision detected
            }
        }

        // Increase difficulty
        if (frameCount % 600 == 0 && numObstacles < MAX_OBSTACLES) { // every 10 seconds
            level++;
            numObstacles++;
            for (int i = 0; i < numObstacles; i++) {
                obstacleSpeeds[i]++; // increase speed
            }
        }

        // Rendering
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderFillRect(renderer, &player);

        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        for (int i = 0; i < numObstacles; i++) {
            SDL_RenderFillRect(renderer, &obstacles[i]);
        }

        // Render level text
        char levelText[20];
        sprintf(levelText, "Level: %d", level);
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, levelText, white);
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_Rect textRect = {10, 10, textSurface->w, textSurface->h};
        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);

        SDL_RenderPresent(renderer);
        SDL_Delay(24); // ~60 FPS
    }
    // Cleanup
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
