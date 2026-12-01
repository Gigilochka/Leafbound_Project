#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <vector>
#include "Player.h"

enum class EnemyType {
    Slug,
    Bee
};

struct Enemy {
    EnemyType type = EnemyType::Slug;
    SDL_Rect destRect = { 0, GROUND_Y + PLAYER_HEIGHT - 84, 104, 94 };
    int startX = 0;
    int startY = 0;
    int patrolRange = 150;
    int speed = 1;
    int dir = -1;
    float wavePhase = 0.0f;
    bool alive = true;
};

void InitEnemies(std::vector<Enemy>& enemies, SDL_Texture*& slugTex, SDL_Texture*& beeTex, SDL_Renderer* renderer);
void UpdateEnemies(std::vector<Enemy>& enemies, Player& player);
void RenderEnemies(const std::vector<Enemy>& enemies, SDL_Texture* slugTex, SDL_Texture* beeTex, SDL_Renderer* renderer, const SDL_Rect& camera);
