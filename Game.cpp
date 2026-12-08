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
    game.ladderTexture = IMG_LoadTexture(game.renderer, "assets/ladder.png");
    game.leftPlatTexture = IMG_LoadTexture(game.renderer, "assets/left_platform.png");
    game.midPlatTexture = IMG_LoadTexture(game.renderer, "assets/platform.png");
    game.rightPlatTexture = IMG_LoadTexture(game.renderer, "assets/right_platform.png");
    game.blockTexture = IMG_LoadTexture(game.renderer, "assets/block.png");
    game.carrotTexture = IMG_LoadTexture(game.renderer, "assets/carrot.png");
    game.hurtTexture = IMG_LoadTexture(game.renderer, "assets/hurt.png");
    game.starTexture = IMG_LoadTexture(game.renderer, "assets/star.png");

    if (game.starTexture == nullptr) {
        std::cout << IMG_GetError() << std::endl;
        return false;
    }

    int groundBottom = GROUND_Y + PLAYER_HEIGHT;

    game.treeRects = {
        // Первая половина уровня (0 - 2400)
        { 510,  groundBottom - 415, 360, 450 },
        { 1140, groundBottom - 475, 420, 510 },
        { 1510, groundBottom - 375, 320, 410 },
        { 2040, groundBottom - 445, 390, 480 },

        // Вторая половина уровня (2400 - 4800)
        { 2560, groundBottom - 430, 380, 465 },
        { 3120, groundBottom - 480, 430, 515 },
        { 3680, groundBottom - 390, 340, 425 },
        { 4250, groundBottom - 455, 400, 490 }
    };

    game.blockRects = {
        // Старая лесенка (район 1520)
        { 1520, groundBottom - 64,  64, 64 },
        { 1584, groundBottom - 64,  64, 64 },
        { 1584, groundBottom - 128, 64, 64 },

        // Новая пирамида из блоков (район 2650)
        { 2650, groundBottom - 64,  64, 64 },
        { 2714, groundBottom - 64,  64, 64 },
        { 2714, groundBottom - 128, 64, 64 },
        { 2778, groundBottom - 64,  64, 64 },

        // Новая высокая стена-ступеньки перед финалом (район 3950)
        { 3950, groundBottom - 64,  64, 64 },
        { 4014, groundBottom - 64,  64, 64 },
        { 4014, groundBottom - 128, 64, 64 },
        { 4078, groundBottom - 64,  64, 64 },
        { 4078, groundBottom - 128, 64, 64 },
        { 4078, groundBottom - 192, 64, 64 }
    };

    game.platforms = {
        // Первая половина уровня
        { 460,  430, 2 },
        { 980,  370, 3 },
        { 1280, 310, 2 },
        { 1700, 390, 3 },

        // Вторая половина уровня (каскад платформ)
        { 2350, 410, 2 },
        { 2880, 360, 3 },
        { 3250, 290, 2 },
        { 3580, 370, 3 },
        { 4220, 340, 3 }
    };

    game.solidRects.clear();
    for (const SDL_Rect& b : game.blockRects) {
        game.solidRects.push_back(b);
    }
    const int segW = 64;
    const int segH = 36;
    for (const Platform& p : game.platforms) {
        int totalW = segW * (p.middleSegments + 2);
        game.solidRects.push_back({ p.x, p.y, totalW, segH });
    }

    game.stars.clear();
    // Первая половина
    game.stars.emplace_back(380, groundBottom - 95);
    game.stars.emplace_back(520, 375);
    game.stars.emplace_back(610, 375);
    game.stars.emplace_back(830, 345);
    game.stars.emplace_back(1060, 315);
    game.stars.emplace_back(1160, 315);
    game.stars.emplace_back(1360, 255);
    game.stars.emplace_back(1598, groundBottom - 180);
    game.stars.emplace_back(1780, 335);
    game.stars.emplace_back(1880, 335);
    game.stars.emplace_back(2240, groundBottom - 90);

    // Вторая половина
    game.stars.emplace_back(2420, 355);
    game.stars.emplace_back(2728, groundBottom - 180);
    game.stars.emplace_back(2960, 305);
    game.stars.emplace_back(3060, 305);
    game.stars.emplace_back(3330, 235);
    game.stars.emplace_back(3660, 315);
    game.stars.emplace_back(3760, 315);
    game.stars.emplace_back(4092, groundBottom - 245);
    game.stars.emplace_back(4310, 285);
    game.stars.emplace_back(4410, 285);
    game.stars.emplace_back(4650, groundBottom - 90); // финальная звезда в конце уровня
    game.starCount = 0;

    InitPlayer(game.player, game.renderer);
    InitEnemies(game.enemies, game.slugTexture, game.beeTex, game.renderer);

    game.running = true;
    game.isDying = false;
    game.deathStartTime = 0;
    game.isWinning = false;
    game.winStartTime = 0;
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

        if (game.player.hp <= 0 && !game.isDying && !game.isWinning) {
            game.isDying = true;
            game.deathStartTime = SDL_GetTicks();
            game.player.invulnTimer = 0;
        }

        if (!game.isDying && !game.isWinning && game.starCount >= static_cast<int>(game.stars.size())) {
            game.isWinning = true;
            game.winStartTime = SDL_GetTicks();
        }

        if (game.isDying) {
            if (SDL_GetTicks() - game.deathStartTime >= 2000) {
                return ShowGameOver(game);
            }
        }
        else {
            if (game.isWinning && SDL_GetTicks() - game.winStartTime >= 2000) {
                return ShowWinMenu(game);
            }

            for (Star& star : game.stars) {
                star.Update();
            }

            const Uint8* state = SDL_GetKeyboardState(NULL);
            UpdatePlayer(game.player, state, game.ladderRect, game.solidRects);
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

        int bgSegments = (LEVEL_WIDTH / SCREEN_WIDTH) + 1;
        for (int i = 0; i < bgSegments; i++) {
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
            for (size_t i = 0; i < game.treeRects.size(); i++) {
                SDL_Rect renderTree = game.treeRects[i];
                renderTree.x -= game.camera.x;
                SDL_RendererFlip treeFlip = (i % 2 == 1) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
                SDL_RenderCopyEx(game.renderer, game.treeTexture, nullptr, &renderTree, 0.0, NULL, treeFlip);
            }
        }

        if (game.ladderTexture != nullptr) {
            SDL_Rect renderLadder = game.ladderRect;
            renderLadder.x -= game.camera.x;
            SDL_RenderCopy(game.renderer, game.ladderTexture, nullptr, &renderLadder);
        }

        if (game.blockTexture != nullptr) {
            for (const SDL_Rect& b : game.blockRects) {
                SDL_Rect dstBlock = b;
                dstBlock.x -= game.camera.x;
                SDL_RenderCopy(game.renderer, game.blockTexture, nullptr, &dstBlock);
            }
        }

        if (game.leftPlatTexture != nullptr && game.midPlatTexture != nullptr && game.rightPlatTexture != nullptr) {
            const int segW = 64;
            const int segH = 36;
            for (const Platform& p : game.platforms) {
                SDL_Rect dstLeft = { p.x - game.camera.x, p.y, segW, segH };
                SDL_RenderCopy(game.renderer, game.leftPlatTexture, nullptr, &dstLeft);

                for (int m = 0; m < p.middleSegments; m++) {
                    SDL_Rect dstMid = { p.x + segW * (m + 1) - game.camera.x, p.y, segW, segH };
                    SDL_RenderCopy(game.renderer, game.midPlatTexture, nullptr, &dstMid);
                }

                SDL_Rect dstRight = { p.x + segW * (p.middleSegments + 1) - game.camera.x, p.y, segW, segH };
                SDL_RenderCopy(game.renderer, game.rightPlatTexture, nullptr, &dstRight);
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

            std::wstring score = L"x" + std::to_wstring(game.starCount);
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
    if (game.ladderTexture != nullptr) SDL_DestroyTexture(game.ladderTexture);
    if (game.leftPlatTexture != nullptr) SDL_DestroyTexture(game.leftPlatTexture);
    if (game.midPlatTexture != nullptr) SDL_DestroyTexture(game.midPlatTexture);
    if (game.rightPlatTexture != nullptr) SDL_DestroyTexture(game.rightPlatTexture);
    if (game.blockTexture != nullptr) SDL_DestroyTexture(game.blockTexture);
    DestroyPlayer(game.player);
    if (game.bgTexture != nullptr) SDL_DestroyTexture(game.bgTexture);
    if (game.renderer != nullptr) SDL_DestroyRenderer(game.renderer);
    if (game.window != nullptr) SDL_DestroyWindow(game.window);
    IMG_Quit();
    SDL_Quit();
}
