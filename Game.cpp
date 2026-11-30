#include "Game.h"
#include <iostream>

bool InitGame(Game& game) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "Ошибка SDL_Init: " << SDL_GetError() << std::endl;
        return false;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        std::cout << "Ошибка IMG_Init: " << IMG_GetError() << std::endl;
        return false;
    }

    game.window = SDL_CreateWindow("Leafbound", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (game.window == nullptr) return false;

    game.renderer = SDL_CreateRenderer(game.window, -1, SDL_RENDERER_ACCELERATED);
    if (game.renderer == nullptr) return false;

    game.bgTexture = IMG_LoadTexture(game.renderer, "assets/middleground.png");
    game.houseTexture = IMG_LoadTexture(game.renderer, "assets/house.png");
    game.carrotTexture = IMG_LoadTexture(game.renderer, "assets/carrot.png");

    InitPlayer(game.player, game.renderer);
    InitEnemies(game.enemies, game.slugTexture, game.renderer);

    game.running = true;
    return true;
}

void RunGame(Game& game) {
    SDL_Event event;

    while (game.running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                game.running = false;
            }
        }

        const Uint8* state = SDL_GetKeyboardState(NULL);
        UpdatePlayer(game.player, state, game.ladderRect);
        UpdateEnemies(game.enemies, game.player);

        int leftMargin = 200;
        int rightMargin = SCREEN_WIDTH - 300;
        int playerScreenX = game.player.destRect.x - game.camera.x;

        if (playerScreenX > rightMargin) {
            game.camera.x = game.player.destRect.x - rightMargin;
        }
        else if (playerScreenX < leftMargin) {
            game.camera.x = game.player.destRect.x - leftMargin;
        }

        if (game.camera.x < 0) game.camera.x = 0;
        if (game.camera.x > LEVEL_WIDTH - SCREEN_WIDTH) game.camera.x = LEVEL_WIDTH - SCREEN_WIDTH;

        SDL_SetRenderDrawColor(game.renderer, 240, 230, 140, 255);
        SDL_RenderClear(game.renderer);

        for (int i = 0; i < 5; i++) {
            SDL_Rect bgRect = { i * SCREEN_WIDTH - game.camera.x, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
            SDL_RendererFlip bgFlip = (i % 2 == 1) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
            SDL_RenderCopyEx(game.renderer, game.bgTexture, nullptr, &bgRect, 0.0, NULL, bgFlip);
        }

        if (game.houseTexture != nullptr) {
            SDL_Rect renderHouse = game.houseRect;
            renderHouse.x -= game.camera.x;
            SDL_RenderCopyEx(game.renderer, game.houseTexture, nullptr, &renderHouse, 0.0, NULL, SDL_FLIP_HORIZONTAL);
        }

        RenderEnemies(game.enemies, game.slugTexture, game.renderer, game.camera);
        RenderPlayer(game.player, game.renderer, game.camera);

        if (game.carrotTexture != nullptr) {
            int totalW = 0, totalH = 0;
            SDL_QueryTexture(game.carrotTexture, NULL, NULL, &totalW, &totalH);
            int frameW = totalW / 4;
            int frame = (SDL_GetTicks() / 180) % 4;
            SDL_Rect srcCarrot = { frame * frameW, 0, frameW, totalH };

            for (int i = 0; i < game.player.hp; i++) {
                SDL_Rect dstCarrot = { 20 + i * 40, 20, frameW * 2, totalH * 2 };
                SDL_RenderCopy(game.renderer, game.carrotTexture, &srcCarrot, &dstCarrot);
            }
        }

        SDL_RenderPresent(game.renderer);
        SDL_Delay(16);
    }
}

void CleanupGame(Game& game) {
    if (game.carrotTexture != nullptr) SDL_DestroyTexture(game.carrotTexture);
    if (game.slugTexture != nullptr) SDL_DestroyTexture(game.slugTexture);
    DestroyPlayer(game.player);
    if (game.houseTexture != nullptr) SDL_DestroyTexture(game.houseTexture);
    if (game.bgTexture != nullptr) SDL_DestroyTexture(game.bgTexture);
    if (game.renderer != nullptr) SDL_DestroyRenderer(game.renderer);
    if (game.window != nullptr) SDL_DestroyWindow(game.window);
    IMG_Quit();
    SDL_Quit();
}
