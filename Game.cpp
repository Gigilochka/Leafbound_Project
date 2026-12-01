#include "Game.h"
#include <iostream>
#include "Menu.h"
#include <string>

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
    game.treeTexture = IMG_LoadTexture(game.renderer, "assets/tree.png");
    game.carrotTexture = IMG_LoadTexture(game.renderer, "assets/carrot.png");
    game.hurtTexture = IMG_LoadTexture(game.renderer, "assets/hurt.png");
    game.starTexture = IMG_LoadTexture(game.renderer, "assets/star.png");
    if (game.starTexture == nullptr) {
        std::cout << IMG_GetError() << std::endl;
        return false;
    }

    game.treeRects = {
        { 620,  GROUND_Y + PLAYER_HEIGHT - 290, 220, 290 },
        { 1180, GROUND_Y + PLAYER_HEIGHT - 330, 250, 330 },
        { 1650, GROUND_Y + PLAYER_HEIGHT - 280, 210, 280 },
        { 2120, GROUND_Y + PLAYER_HEIGHT - 320, 240, 320 }
    };

    game.stars.clear();
    game.stars.emplace_back(460, GROUND_Y - 20);
    game.stars.emplace_back(720, GROUND_Y - 110);
    game.stars.emplace_back(950, GROUND_Y - 20);
    game.stars.emplace_back(1120, GROUND_Y - 120);
    game.stars.emplace_back(1380, GROUND_Y - 105);
    game.stars.emplace_back(1680, GROUND_Y - 20);
    game.stars.emplace_back(1980, GROUND_Y - 115);
    game.stars.emplace_back(2250, GROUND_Y - 40);
    game.starCount = 0;

    InitPlayer(game.player, game.renderer);
    InitEnemies(game.enemies, game.slugTexture, game.beeTex, game.renderer);

    game.running = true;
    game.isDying = false;
    game.deathStartTime = 0;
    return true;
}

static MenuAction RunLevel(Game& game) {
    SDL_Event event;

    while (game.running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                return MenuAction::Exit;
            }

            if (event.type == SDL_KEYDOWN &&
                event.key.repeat == 0 &&
                event.key.keysym.sym == SDLK_ESCAPE) {

                MenuAction action = ShowPauseMenu(game);

                if (action != MenuAction::Continue) {
                    return action;
                }
            }
        }

        if (game.player.hp <= 0 && !game.isDying) {
            game.isDying = true;
            game.deathStartTime = SDL_GetTicks();
            game.player.destRect.y = GROUND_Y;
            game.player.invulnTimer = 0;
        }

        if (game.isDying) {
            if (SDL_GetTicks() - game.deathStartTime >= 2000) {
                return ShowGameOver(game);
            }
        }
        else {
            for (Star& star : game.stars) {
                star.Update();
            }

            const Uint8* state = SDL_GetKeyboardState(NULL);
            UpdatePlayer(game.player, state, game.ladderRect);
            UpdateEnemies(game.enemies, game.player);

            for (Star& star : game.stars) {
                if (star.Collect(game.player.destRect)) {
                    game.starCount++;
                }
            }
        }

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

        for (int i = 0; i < 3; i++) {
            SDL_Rect bgRect = { i * SCREEN_WIDTH - game.camera.x, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
            SDL_RendererFlip bgFlip = (i % 2 == 1) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
            SDL_RenderCopyEx(game.renderer, game.bgTexture, nullptr, &bgRect, 0.0, NULL, bgFlip);
        }

        if (game.houseTexture != nullptr) {
            SDL_Rect renderHouse = game.houseRect;
            renderHouse.x -= game.camera.x;
            SDL_RenderCopyEx(game.renderer, game.houseTexture, nullptr, &renderHouse, 0.0, NULL, SDL_FLIP_HORIZONTAL);
        }

        if (game.treeTexture != nullptr) {
            for (const SDL_Rect& tree : game.treeRects) {
                SDL_Rect renderTree = tree;
                renderTree.x -= game.camera.x;
                SDL_RenderCopy(game.renderer, game.treeTexture, nullptr, &renderTree);
            }
        }

        for (Star& star : game.stars) {
            star.Render(game.renderer, game.starTexture, game.camera);
        }

        RenderEnemies(game.enemies, game.slugTexture, game.beeTex, game.renderer, game.camera);

        if (game.isDying && game.hurtTexture != nullptr) {
            int totalW = 0, totalH = 0;
            SDL_QueryTexture(game.hurtTexture, NULL, NULL, &totalW, &totalH);
            int frameW = totalW / 2;
            int frame = ((SDL_GetTicks() - game.deathStartTime) / 220) % 2;

            SDL_Rect srcHurt = { frame * frameW, 0, frameW, totalH };
            SDL_Rect dstHurt = game.player.destRect;
            dstHurt.x -= game.camera.x;
            SDL_RenderCopy(game.renderer, game.hurtTexture, &srcHurt, &dstHurt);
        }
        else {
            RenderPlayer(game.player, game.renderer, game.camera);
        }

        if (game.carrotTexture != nullptr) {
            int totalW = 0, totalH = 0;
            SDL_QueryTexture(game.carrotTexture, NULL, NULL, &totalW, &totalH);
            int frameW = totalW / 4;
            int frame = (SDL_GetTicks() / 180) % 4;
            SDL_Rect srcCarrot = { frame * frameW, 0, frameW, totalH };

            for (int i = 0; i < game.player.hp; i++) {
                SDL_Rect dstCarrot = { 14 + i * 46, 12, 58, 58 };
                SDL_RenderCopy(game.renderer, game.carrotTexture, &srcCarrot, &dstCarrot);
            }

        }

        if (game.starTexture != nullptr) {
            int totalW = 0, totalH = 0;
            SDL_QueryTexture(game.starTexture, NULL, NULL, &totalW, &totalH);
            int frameW = totalW / 6;
            int frame = (SDL_GetTicks() / 120) % 6;

            SDL_Rect srcStar = { frame * frameW, 0, frameW, totalH };
            SDL_Rect panel = { SCREEN_WIDTH - 170, 15, 150, 65 };

            SDL_SetRenderDrawColor(game.renderer, 25, 80, 55, 255);
            SDL_RenderFillRect(game.renderer, &panel);

            SDL_SetRenderDrawColor(game.renderer, 220, 230, 180, 255);
            SDL_RenderDrawRect(game.renderer, &panel);

            SDL_Rect dstStar = { SCREEN_WIDTH - 160, 22, 50, 50 };
            SDL_RenderCopy(game.renderer, game.starTexture, &srcStar, &dstStar);

            std::wstring score = L"×" + std::to_wstring(game.starCount);
            DrawText(game.renderer, score.c_str(), SCREEN_WIDTH - 65, 47, 80, 5);
        }

        SDL_RenderPresent(game.renderer);
        SDL_Delay(16);
    }
    return MenuAction::Exit;
}

void RunGame(Game& game) {
    bool needReset = false;
    MenuAction action = ShowMainMenu(game);

    while (game.running && action != MenuAction::Exit) {
        if (action == MenuAction::MainMenu) {
            action = ShowMainMenu(game);
            continue;
        }

        if (needReset) {
            bool fullscreen = (SDL_GetWindowFlags(game.window) & SDL_WINDOW_FULLSCREEN) != 0;
            CleanupGame(game);
            game = Game{};

            if (!InitGame(game)) {
                game.running = false;
                return;
            }

            if (fullscreen) {
                SDL_SetWindowFullscreen(game.window, SDL_WINDOW_FULLSCREEN_DESKTOP);
            }

            SDL_RenderSetLogicalSize(game.renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
        }

        action = RunLevel(game);
        needReset = true;
    }

    game.running = false;
}

void CleanupGame(Game& game) {
    if (game.carrotTexture != nullptr) SDL_DestroyTexture(game.carrotTexture);
    if (game.slugTexture != nullptr) SDL_DestroyTexture(game.slugTexture);
    if (game.beeTex != nullptr) SDL_DestroyTexture(game.beeTex);
    if (game.starTexture != nullptr) SDL_DestroyTexture(game.starTexture);
    if (game.hurtTexture != nullptr) SDL_DestroyTexture(game.hurtTexture);
    if (game.houseTexture != nullptr) SDL_DestroyTexture(game.houseTexture);
    if (game.treeTexture != nullptr) SDL_DestroyTexture(game.treeTexture);
    DestroyPlayer(game.player);
    if (game.bgTexture != nullptr) SDL_DestroyTexture(game.bgTexture);
    if (game.renderer != nullptr) SDL_DestroyRenderer(game.renderer);
    if (game.window != nullptr) SDL_DestroyWindow(game.window);
    IMG_Quit();
    SDL_Quit();
}
