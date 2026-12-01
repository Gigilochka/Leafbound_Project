#include "Player.h"
#include "PlayerAnimation.h"
#include "PlayerPhysics.h"

void InitPlayer(Player& player, SDL_Renderer* renderer) {
    LoadPlayerAnimations(player, renderer);
    player.destRect = { PLAYER_START_X, PLAYER_START_Y, PLAYER_WIDTH, PLAYER_HEIGHT };
    player.srcRect = { 0, 0, IDLE_FRAME_W, IDLE_FRAME_H };
}

void UpdatePlayer(Player& player, const Uint8* state, const SDL_Rect& ladderRect, const std::vector<SDL_Rect>& solids) {
    player.isMoving = false;

    if (player.invulnTimer > 0) player.invulnTimer--;

    UpdatePlayerClimbing(player, state, ladderRect);
    if (!player.isClimbing) {
        UpdatePlayerMovement(player, state, ladderRect, solids);
    }

    if (player.destRect.x <= SCREEN_MARGIN) {
        player.destRect.x = SCREEN_MARGIN;
        player.isMoving = false;
    }
    if (player.destRect.x + player.destRect.w >= LEVEL_WIDTH - SCREEN_MARGIN) {
        player.destRect.x = LEVEL_WIDTH - SCREEN_MARGIN - player.destRect.w;
        player.isMoving = false;
    }
    if (player.destRect.y < 0) player.destRect.y = 0;

    UpdatePlayerAnimation(player, state);
}

void RenderPlayer(const Player& player, SDL_Renderer* renderer, const SDL_Rect& camera) {
    SDL_Texture* tex = player.idleTexture;

    if (player.invulnTimer > 0 && (player.invulnTimer / 5) % 2 == 0) return;

    if (player.isClimbing) tex = player.climbTexture;
    else if (!player.isGrounded) tex = (player.velocityY < 0) ? player.jumpTexture : player.fallTexture;
    else if (player.isMoving) tex = player.skipTexture;

    if (tex != nullptr) {
        SDL_Rect renderRect = player.destRect;
        renderRect.x -= camera.x;
        SDL_RenderCopyEx(renderer, tex, &player.srcRect, &renderRect, 0.0, NULL, player.flip);
    }
}

void DestroyPlayer(Player& player) {
    DestroyPlayerAnimations(player);
}
