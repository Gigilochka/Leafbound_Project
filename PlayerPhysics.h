#pragma once
#include <vector>
#include "Player.h"

void UpdatePlayerClimbing(Player& player, const Uint8* state, const SDL_Rect& ladderRect);
void UpdatePlayerMovement(Player& player, const Uint8* state, const SDL_Rect& ladderRect, const std::vector<SDL_Rect>& solids);
