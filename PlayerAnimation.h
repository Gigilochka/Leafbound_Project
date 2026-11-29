#pragma once
#include "Player.h"

void LoadPlayerAnimations(Player& player, SDL_Renderer* renderer);
void UpdatePlayerAnimation(Player& player, const Uint8* state);
void DestroyPlayerAnimations(Player& player);
