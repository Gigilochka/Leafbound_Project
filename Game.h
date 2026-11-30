#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <vector>
#include "Player.h"
#include "Enemy.h"

struct Game {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* bgTexture = nullptr;
    SDL_Texture* houseTexture = nullptr;
    SDL_Texture* carrotTexture = nullptr;

    SDL_Rect houseRect = { PLAYER_START_X - 40, GROUND_Y + PLAYER_HEIGHT - 405, 520, 420 };
    SDL_Rect ladderRect = { -1000, -1000, 0, 0 };

    Player player;
    bool running = false;
    SDL_Rect camera = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

    SDL_Texture* slugTexture = nullptr;
    std::vector<Enemy> enemies;
};

bool InitGame(Game& game);
void RunGame(Game& game);
void CleanupGame(Game& game);
