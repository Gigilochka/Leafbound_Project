#include "PlayerPhysics.h"

void UpdatePlayerClimbing(Player& player, const Uint8* state, const SDL_Rect& ladderRect) {
    if (player.climbCooldown > 0) player.climbCooldown--;

    SDL_Rect climbZone = { ladderRect.x - 10, ladderRect.y - 15, ladderRect.w / 2 + 10, ladderRect.h + 15 };
    bool onLadder = SDL_HasIntersection(&player.destRect, &climbZone);
    bool pressingSide = state[SDL_SCANCODE_A] || state[SDL_SCANCODE_D];

    if (!player.isClimbing && onLadder && !pressingSide && player.climbCooldown == 0) {
        bool wantUp = state[SDL_SCANCODE_W] && (player.destRect.y + player.destRect.h > ladderRect.y + 25);
        bool wantDown = state[SDL_SCANCODE_S] && (player.destRect.y < GROUND_Y);

        if (wantUp || wantDown) {
            player.isClimbing = true;
            player.isGrounded = false;
            player.velocityY = 0.0f;
            player.destRect.x = climbZone.x + climbZone.w / 2 - player.destRect.w / 2;
            if (wantDown) player.destRect.y += 6;
        }
    }

    if (!player.isClimbing) return;

    if (state[SDL_SCANCODE_SPACE]) {
        player.isClimbing = false;
        player.climbCooldown = 18;
        return;
    }

    if (state[SDL_SCANCODE_W]) player.destRect.y -= CLIMB_SPEED;
    if (state[SDL_SCANCODE_S]) player.destRect.y += CLIMB_SPEED;

    if (player.destRect.y + player.destRect.h <= ladderRect.y + 5) {
        player.destRect.y = ladderRect.y - player.destRect.h;
        player.isClimbing = false;
        player.isGrounded = true;
        player.climbCooldown = 18;
    }
    else if (player.destRect.y >= GROUND_Y) {
        player.destRect.y = GROUND_Y;
        player.isClimbing = false;
        player.isGrounded = true;
        player.climbCooldown = 15;
    }
    else if (!onLadder) {
        player.isClimbing = false;
    }
}

void UpdatePlayerMovement(Player& player, const Uint8* state, const SDL_Rect& ladderRect, const std::vector<SDL_Rect>& solids) {
    int prevBottom = player.destRect.y + player.destRect.h;

    bool jumpKeyDown = state[SDL_SCANCODE_W] || state[SDL_SCANCODE_SPACE];
    bool jumpJustPressed = jumpKeyDown && !player.jumpPressedLastFrame;
    player.jumpPressedLastFrame = jumpKeyDown;

    if (jumpJustPressed) {
        if (player.isGrounded && player.climbCooldown == 0) {
            player.velocityY = JUMP_FORCE;
            player.isGrounded = false;
            player.canDoubleJump = true;
        }
        else if (!player.isGrounded && player.canDoubleJump) {
            player.velocityY = JUMP_FORCE;
            player.canDoubleJump = false;
        }
    }

    player.velocityY += GRAVITY;
    player.destRect.y += static_cast<int>(player.velocityY);

    int currBottom = player.destRect.y + player.destRect.h;
    int centerX = player.destRect.x + player.destRect.w / 2;
    bool overLadderTop = (centerX >= ladderRect.x && centerX <= ladderRect.x + ladderRect.w);

    bool landedOnSolid = false;
    if (player.velocityY >= 0) {
        for (const SDL_Rect& s : solids) {
            bool overSolid = (player.destRect.x + player.destRect.w - 20 > s.x) && (player.destRect.x + 20 < s.x + s.w);
            if (overSolid && prevBottom <= s.y + 14 && currBottom >= s.y) {
                player.destRect.y = s.y - player.destRect.h;
                player.velocityY = 0.0f;
                player.isGrounded = true;
                landedOnSolid = true;
                break;
            }
        }
    }

    if (!landedOnSolid) {
        if (player.velocityY >= 0 && overLadderTop && prevBottom <= ladderRect.y + 12 && currBottom >= ladderRect.y) {
            player.destRect.y = ladderRect.y - player.destRect.h;
            player.velocityY = 0.0f;
            player.isGrounded = true;
        }
        else if (player.destRect.y >= GROUND_Y) {
            player.destRect.y = GROUND_Y;
            player.velocityY = 0.0f;
            player.isGrounded = true;
        }
        else {
            player.isGrounded = false;
        }
    }

    SDL_RendererFlip oldFlip = player.flip;
    if (state[SDL_SCANCODE_A]) {
        player.destRect.x -= PLAYER_SPEED;
        player.isMoving = true;
        player.flip = SDL_FLIP_HORIZONTAL;
    }
    if (state[SDL_SCANCODE_D]) {
        player.destRect.x += PLAYER_SPEED;
        player.isMoving = true;
        player.flip = SDL_FLIP_NONE;
    }
    if (state[SDL_SCANCODE_A] && state[SDL_SCANCODE_D]) {
        player.isMoving = false;
        player.flip = oldFlip;
    }
}
