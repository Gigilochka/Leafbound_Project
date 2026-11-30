#include "mape.h"
#include "Constants.h"
#include <iostream>

static void AddObject(GameMap& map, SDL_Texture* tex, int x, int w, int h, bool solid = true) {
    if (tex == nullptr) return;
    int groundBottom = GROUND_Y + PLAYER_HEIGHT;
    map.objects.push_back({ tex,{ x, groundBottom - h, w, h }, solid });
}

void InitMap(GameMap& map, SDL_Renderer* renderer) {
    map.caveTex = IMG_LoadTexture(renderer, "assets/cave.png");
    if (map.caveTex == nullptr) {
        std::cout << "Ошибка загрузки assets/cave.png: " << IMG_GetError() << std::endl;
    }

    AddObject(map, map.caveTex, 550, 160, 180, true);
    AddObject(map, map.caveTex, 1200, 160, 180, true);
    AddObject(map, map.caveTex, 2200, 160, 180, true);
}

void RenderMap(const GameMap& map, SDL_Renderer* renderer, const SDL_Rect& camera) {
    for (const MapObject& obj : map.objects) {
        SDL_Rect dst = obj.destRect;
        dst.x -= camera.x;
        SDL_RenderCopy(renderer, obj.texture, nullptr, &dst);
    }
}

void DestroyMap(GameMap& map) {
    if (map.caveTex != nullptr) {
        SDL_DestroyTexture(map.caveTex);
        map.caveTex = nullptr;
    }
}
