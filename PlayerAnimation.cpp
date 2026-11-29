#include "PlayerAnimation.h"
#include <iostream>

static SDL_Texture* LoadTextureWithSize(SDL_Renderer* renderer, const char* path, int frames, int& frameW, int& frameH) {
    SDL_Texture* tex = IMG_LoadTexture(renderer, path);
    if (tex == nullptr) {
        std::cout << "Ошибка загрузки " << path << ": " << IMG_GetError() << std::endl;
        return nullptr;
    }
    int totalW = 0, totalH = 0;
    SDL_QueryTexture(tex, NULL, NULL, &totalW, &totalH);
    frameW = totalW / frames;
    frameH = totalH;
    return tex;
}

static void SetAnimationFrame(Player& player, int frameW, int frameH, int frameCount, int speed) {
    int frame = (SDL_GetTicks() / speed) % frameCount;
    player.srcRect = { frame * frameW, 0, frameW, frameH };
}

void LoadPlayerAnimations(Player& player, SDL_Renderer* renderer) {
    int idleW = 0, idleH = 0;
    player.idleTexture = LoadTextureWithSize(renderer, "assets/idle.png", SPRITE_IDLE_COUNT, idleW, idleH);
    player.skipTexture = LoadTextureWithSize(renderer, "assets/skip.png", SPRITE_SKIP_COUNT, player.skipFrameW, player.skipFrameH);
    player.jumpTexture = LoadTextureWithSize(renderer, "assets/jump.png", SPRITE_JUMP_COUNT, player.jumpFrameW, player.jumpFrameH);
    player.fallTexture = LoadTextureWithSize(renderer, "assets/fall.png", SPRITE_FALL_COUNT, player.fallFrameW, player.fallFrameH);
    player.climbTexture = LoadTextureWithSize(renderer, "assets/climb.png", SPRITE_CLIMB_COUNT, player.climbFrameW, player.climbFrameH);
}

void UpdatePlayerAnimation(Player& player, const Uint8* state) {
    if (player.isClimbing) {
        int frame = (state[SDL_SCANCODE_W] || state[SDL_SCANCODE_S])
            ? (SDL_GetTicks() / ANIMATION_CLIMB_SPEED) % SPRITE_CLIMB_COUNT : 0;
        player.srcRect = { frame * player.climbFrameW, 0, player.climbFrameW, player.climbFrameH };
    }
    else if (!player.isGrounded) {
        if (player.velocityY < 0)
            SetAnimationFrame(player, player.jumpFrameW, player.jumpFrameH, SPRITE_JUMP_COUNT, ANIMATION_JUMP_SPEED);
        else
            SetAnimationFrame(player, player.fallFrameW, player.fallFrameH, SPRITE_FALL_COUNT, ANIMATION_FALL_SPEED);
    }
    else if (player.isMoving) {
        SetAnimationFrame(player, player.skipFrameW, player.skipFrameH, SPRITE_SKIP_COUNT, ANIMATION_SKIP_SPEED);
    }
    else {
        SetAnimationFrame(player, IDLE_FRAME_W, IDLE_FRAME_H, SPRITE_IDLE_COUNT, ANIMATION_IDLE_SPEED);
    }
}

void DestroyPlayerAnimations(Player& player) {
    SDL_Texture* textures[] = { player.idleTexture, player.skipTexture, player.jumpTexture, player.fallTexture, player.climbTexture };
    for (SDL_Texture* tex : textures) {
        if (tex != nullptr) SDL_DestroyTexture(tex);
    }
}
