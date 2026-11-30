#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <vector>

struct MapObject {
    SDL_Texture* texture = nullptr;
    SDL_Rect destRect = { 0, 0, 0, 0 };
    bool solid = true;
};

struct GameMap {
    SDL_Texture* caveTex = nullptr;
    std::vector<MapObject> objects;
};

void InitMap(GameMap& map, SDL_Renderer* renderer);
void RenderMap(const GameMap& map, SDL_Renderer* renderer, const SDL_Rect& camera);
void DestroyMap(GameMap& map);
