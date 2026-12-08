#include "Enemy.h"
#include <cmath>

void InitEnemies(std::vector<Enemy>& enemies, SDL_Texture*& slugTex, SDL_Texture*& beeTex, SDL_Renderer* renderer) {
    slugTex = IMG_LoadTexture(renderer, "assets/slug.png");
    beeTex = IMG_LoadTexture(renderer, "assets/bee.png");

    int slugSpawns[][3] = {
        { 720,  140, 1 },
        { 1380, 170, 2 },
        { 1980, 150, 2 },
        { 2480, 120, 2 },
        { 3150, 220, 2 },
        { 3720, 160, 2 },
        { 4420, 200, 3 }
    };

    for (auto& s : slugSpawns) {
        Enemy e;
        e.startX = s[0];
        e.destRect.x = s[0];
        e.patrolRange = s[1];
        e.speed = s[2];
        enemies.push_back(e);
    }

    int beeSpawns[][4] = {
        { 1050, GROUND_Y - 65,  180, 2 },
        { 1720, GROUND_Y - 85,  200, 3 },
        { 2680, GROUND_Y - 140, 240, 3 },
        { 3450, GROUND_Y - 95,  220, 3 },
        { 4250, GROUND_Y - 160, 260, 4 }
    };

    for (auto& b : beeSpawns) {
        Enemy bee;
        bee.type = EnemyType::Bee;
        bee.startX = b[0];
        bee.startY = b[1];
        bee.destRect = { bee.startX, bee.startY, 98, 86 };
        bee.patrolRange = b[2];
        bee.speed = b[3];
        enemies.push_back(bee);
    }
}

void UpdateEnemies(std::vector<Enemy>& enemies, Player& player) {
    for (Enemy& e : enemies) {
        if (!e.alive) continue;

        e.destRect.x += e.speed * e.dir;
        if (e.destRect.x <= e.startX - e.patrolRange) e.dir = 1;
        if (e.destRect.x >= e.startX + e.patrolRange) e.dir = -1;

        if (e.type == EnemyType::Bee) {
            e.wavePhase += 0.08f;
            e.destRect.y = e.startY + static_cast<int>(std::sin(e.wavePhase) * 18.0f);
        }

        if (player.invulnTimer == 0 && SDL_HasIntersection(&player.destRect, &e.destRect)) {
            int playerBottom = player.destRect.y + player.destRect.h;
            if (player.velocityY > 0 && playerBottom <= e.destRect.y + e.destRect.h / 2 + 12) {
                e.alive = false;
                player.velocityY = JUMP_FORCE * 0.8f;
                player.canDoubleJump = true;
            }
            else {
                player.hp--;
                player.invulnTimer = 90;
                player.velocityY = -6.0f;
            }
        }
    }
}

void RenderEnemies(const std::vector<Enemy>& enemies, SDL_Texture* slugTex, SDL_Texture* beeTex, SDL_Renderer* renderer, const SDL_Rect& camera) {
    if (slugTex == nullptr && beeTex == nullptr) return;

    for (const Enemy& e : enemies) {
        if (!e.alive) continue;

        SDL_Texture* tex = (e.type == EnemyType::Bee) ? beeTex : slugTex;
        if (tex == nullptr) continue;

        int totalW = 0, totalH = 0;
        SDL_QueryTexture(tex, NULL, NULL, &totalW, &totalH);

        int frameCount = (e.type == EnemyType::Bee) ? 8 : 4;
        int animSpeed = (e.type == EnemyType::Bee) ? 100 : 180;

        int frame = (SDL_GetTicks() / animSpeed) % frameCount;
        int frameW = totalW / frameCount;
        SDL_Rect srcRect = { frame * frameW, 0, frameW, totalH };

        SDL_Rect dst = e.destRect;
        dst.x -= camera.x;
        SDL_RendererFlip flip = (e.dir > 0) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
        SDL_RenderCopyEx(renderer, tex, &srcRect, &dst, 0.0, NULL, flip);
    }
}
