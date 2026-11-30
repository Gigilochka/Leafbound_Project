#include "Enemy.h"
#include <cmath>

void InitEnemies(std::vector<Enemy>& enemies, SDL_Texture*& slugTex, SDL_Texture*& beeTex, SDL_Renderer* renderer) {
    slugTex = IMG_LoadTexture(renderer, "assets/slug.png");
    beeTex = IMG_LoadTexture(renderer, "assets/bee.png");

    int spawns[][3] = {
        { 650,  150, 1 },
        { 1200, 220, 2 },
        { 1950, 180, 1 }
    };

    for (auto& s : spawns) {
        Enemy e;
        e.startX = s[0];
        e.destRect.x = s[0];
        e.patrolRange = s[1];
        e.speed = s[2];
        enemies.push_back(e);
    }

    Enemy bee;
    bee.type = EnemyType::Bee;
    bee.startX = 900;
    bee.startY = GROUND_Y - 60;
    bee.destRect = { bee.startX, bee.startY, 64, 48 };
    bee.patrolRange = 220;
    bee.speed = 3;
    enemies.push_back(bee);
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

        if (player.hp > 0 && SDL_HasIntersection(&player.destRect, &e.destRect)) {
            int playerBottom = player.destRect.y + player.destRect.h;
            if (player.velocityY > 0 && playerBottom <= e.destRect.y + e.destRect.h / 2 + 12) {
                e.alive = false;
                player.velocityY = JUMP_FORCE * 0.8f;
                player.canDoubleJump = true;
            }
            else if (player.invulnTimer == 0) {
                player.hp--;
                player.invulnTimer = 90;
                player.velocityY = -6.0f;
                if (player.hp <= 0) {
                    player.destRect = { PLAYER_START_X, PLAYER_START_Y, PLAYER_WIDTH, PLAYER_HEIGHT };
                    player.hp = 3;
                }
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

