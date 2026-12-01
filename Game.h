#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <vector>
#include "Player.h"
#include "Enemy.h"
#include "Star.h"

struct Platform {
    int x;
    int y;
    int middleSegments;
};

struct Game {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* bgTexture = nullptr;
    SDL_Texture* houseTexture = nullptr;
    SDL_Texture* treeTexture = nullptr;
    SDL_Texture* ladderTexture = nullptr;
    SDL_Texture* leftPlatTexture = nullptr;
    SDL_Texture* midPlatTexture = nullptr;
    SDL_Texture* rightPlatTexture = nullptr;
    SDL_Texture* blockTexture = nullptr;
    SDL_Texture* carrotTexture = nullptr;
    SDL_Texture* starTexture = nullptr;
    SDL_Texture* hurtTexture = nullptr;

    SDL_Rect houseRect = { PLAYER_START_X - 80, GROUND_Y + PLAYER_HEIGHT - 445, 530, 465 };
    SDL_Rect ladderRect = { 760, GROUND_Y + PLAYER_HEIGHT - 190, 170, 190 };

    std::vector<SDL_Rect> treeRects;
    std::vector<Platform> platforms;
    std::vector<SDL_Rect> blockRects;
    std::vector<SDL_Rect> solidRects;

    Player player;
    bool running = false;
    bool isDying = false;
    Uint32 deathStartTime = 0;

    bool isWinning = false;
    Uint32 winStartTime = 0;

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
