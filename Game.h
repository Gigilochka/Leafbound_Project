#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include "Player.h"
#include "Enemy.h"
#include "Star.h"
#include <vector>

struct Game {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* bgTexture = nullptr;
    SDL_Texture* ladderTexture = nullptr;
    SDL_Rect ladderRect = { 350, 420, 160, 180 };
    Player player;
    Enemy snail;
    bool running = false;
    SDL_Rect camera = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
    SDL_Texture* carrotTexture = nullptr;

    SDL_Texture* slugTexture = nullptr;
    SDL_Texture* beeTex = nullptr;
    std::vector<Enemy> enemies;
    std::vector<Star> stars;
    SDL_Texture* starTexture = nullptr;
    int starCount = 0;

};

bool InitGame(Game& game);
void RunGame(Game& game);
void CleanupGame(Game& game);
