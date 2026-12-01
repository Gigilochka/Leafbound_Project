#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include "Player.h"
#include "Enemy.h"
#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <vector>
#include "Player.h"
#include "Enemy.h"
#include "Star.h"

struct Game {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* bgTexture = nullptr;
    SDL_Texture* houseTexture = nullptr;
    SDL_Texture* treeTexture = nullptr;
    SDL_Texture* carrotTexture = nullptr;
    SDL_Texture* starTexture = nullptr;
    SDL_Texture* hurtTexture = nullptr;

    SDL_Rect houseRect = { PLAYER_START_X - 90, GROUND_Y + PLAYER_HEIGHT - 434, 520, 456 };
    SDL_Rect ladderRect = { -1000, -1000, 0, 0 };
    std::vector<SDL_Rect> treeRects;

    Player player;
    bool running = false;
    bool isDying = false;
    Uint32 deathStartTime = 0;

    SDL_Rect camera = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

    SDL_Texture* slugTexture = nullptr;
    SDL_Texture* beeTex = nullptr;
    std::vector<Enemy> enemies;

    std::vector<Star> stars;
    int starCount = 0;
};

bool InitGame(Game& game);
void RunGame(Game& game);
void CleanupGame(Game& game);
