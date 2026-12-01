#include "Menu.h"
#include "Game.h"
#include <vector>
#include <cwchar>
#include <algorithm>

struct Glyph {
    wchar_t letter;
    Uint8 rows[7];
};

const Glyph font[] = {
  { L'А',{ 14,17,17,31,17,17,17 } },
  { L'Б',{ 31,16,16,30,17,17,30 } },
  { L'В',{ 30,17,17,30,17,17,30 } },
  { L'Г',{ 31,16,16,16,16,16,16 } },
  { L'Д',{ 6,10,10,10,10,31,17 } },
  { L'Е',{ 31,16,16,30,16,16,31 } },
  { L'Ё',{ 10,0,31,16,30,16,31 } },
  { L'Ж',{ 21,21,14,4,14,21,21 } },
  { L'З',{ 30,1,1,14,1,1,30 } },
  { L'И',{ 17,17,19,21,25,17,17 } },
  { L'Й',{ 10,4,17,19,21,25,17 } },
  { L'К',{ 17,18,20,24,20,18,17 } },
  { L'Л',{ 7,9,9,9,9,9,17 } },
  { L'М',{ 17,27,21,21,17,17,17 } },
  { L'Н',{ 17,17,17,31,17,17,17 } },
  { L'О',{ 14,17,17,17,17,17,14 } },
  { L'П',{ 31,17,17,17,17,17,17 } },
  { L'Р',{ 30,17,17,30,16,16,16 } },
  { L'С',{ 14,17,16,16,16,17,14 } },
  { L'Т',{ 31,4,4,4,4,4,4 } },
  { L'У',{ 17,17,17,15,1,17,14 } },
  { L'Ф',{ 4,14,21,21,21,14,4 } },
  { L'Х',{ 17,17,10,4,10,17,17 } },
  { L'Ц',{ 18,18,18,18,18,31,1 } },
  { L'Ч',{ 17,17,17,15,1,1,1 } },
  { L'Ш',{ 21,21,21,21,21,21,31 } },
  { L'Щ',{ 21,21,21,21,21,31,1 } },
  { L'Ъ',{ 24,8,8,14,9,9,14 } },
  { L'Ы',{ 17,17,17,29,21,21,29 } },
  { L'Ь',{ 16,16,16,30,17,17,30 } },
  { L'Э',{ 14,17,1,15,1,17,14 } },
  { L'Ю',{ 18,21,21,29,21,21,18 } },
  { L'Я',{ 15,17,17,15,5,9,17 } },
  { L'L',{ 16,16,16,16,16,16,31 } },
  { L'E',{ 31,16,16,30,16,16,31 } },
  { L'A',{ 14,17,17,31,17,17,17 } },
  { L'F',{ 31,16,16,30,16,16,16 } },
  { L'B',{ 30,17,17,30,17,17,30 } },
  { L'O',{ 14,17,17,17,17,17,14 } },
  { L'U',{ 17,17,17,17,17,17,14 } },
  { L'N',{ 17,25,21,19,17,17,17 } },
  { L'D',{ 30,17,17,17,17,17,30 } },
  { L'R',{ 30,17,17,30,20,18,17 } },
  { L'T',{ 31,4,4,4,4,4,4 } },
  { L'S',{ 15,16,16,14,1,1,30 } },
  { L'C',{ 14,17,16,16,16,17,14 } },
  { L'-',{ 0,0,0,31,0,0,0 } },
  { L'?',{ 14,17,1,2,4,0,4 } },
  { L'0',{ 14,17,19,21,25,17,14 } },
{ L'1',{ 4,12,4,4,4,4,14 } },
{ L'2',{ 14,17,1,2,4,8,31 } },
{ L'3',{ 30,1,1,14,1,1,30 } },
{ L'4',{ 2,6,10,18,31,2,2 } },
{ L'5',{ 31,16,16,30,1,1,30 } },
{ L'6',{ 14,16,16,30,17,17,14 } },
{ L'7',{ 31,1,2,4,8,8,8 } },
{ L'8',{ 14,17,17,14,17,17,14 } },
{ L'9',{ 14,17,17,15,1,1,14 } },
{ L'×',{ 0,17,10,4,10,17,0 } }

};

// Отрисовка текста по центру
void DrawText(SDL_Renderer* renderer,
    const wchar_t* text,
    int centerX, int centerY,
    int maxWidth, int scale) {

    int count = static_cast<int>(std::wcslen(text));

    while (scale > 1 &&
        (count * 6 - 1) * scale > maxWidth) {
        scale--;
    }

    int x = centerX - (count * 6 - 1) * scale / 2;
    int y = centerY - 7 * scale / 2;

    SDL_SetRenderDrawColor(
        renderer, 247, 244, 215, 255
    );

    for (int i = 0; i < count; i++) {
        for (const Glyph& glyph : font) {

            if (glyph.letter != text[i]) {
                continue;
            }

            for (int row = 0; row < 7; row++) {
                for (int col = 0; col < 5; col++) {

                    if (glyph.rows[row] & (1 << (4 - col))) {
                        SDL_Rect pixel = {
                          x + col * scale,
                          y + row * scale,
                          scale,
                          scale
                        };

                        SDL_RenderFillRect(renderer, &pixel);
                    }
                }
            }

            break;
        }

        x += 6 * scale;
    }
}
int Choose(Game& game,
    const wchar_t* title,
    const std::vector<const wchar_t*>& buttons,
    const std::vector<const wchar_t*>& lines = {}) {

    int selected = 0;
    int count = static_cast<int>(buttons.size());
    int lineCount = static_cast<int>(lines.size());

    int width = (std::min)(540, SCREEN_WIDTH - 24);
    int height = (std::min)(440, SCREEN_HEIGHT - 24);

    int centerX = SCREEN_WIDTH / 2;

    SDL_Rect panel = {
      (SCREEN_WIDTH - width) / 2,
      (SCREEN_HEIGHT - height) / 2,
      width,
      height
    };

    int top = panel.y + 76 + lineCount * 27;

    int slot = (std::min)(
        65, (panel.y + height - 40 - top) / count
        );

    int buttonHeight = slot - 9;

    std::vector<SDL_Rect> rects;

    for (int i = 0; i < count; i++) {
        rects.push_back({
          panel.x + 26,
          top + i * slot,
          panel.w - 52,
          buttonHeight
            });
    }

    SDL_RenderSetLogicalSize(
        game.renderer, SCREEN_WIDTH, SCREEN_HEIGHT
    );

    SDL_Event event;

    while (game.running) {

        // Обработка событий
        while (SDL_PollEvent(&event)) {

            if (event.type == SDL_QUIT) {
                return -2;
            }

            if (event.type == SDL_KEYDOWN &&
                event.key.repeat == 0) {

                switch (event.key.keysym.sym) {

                case SDLK_UP:
                    selected = (selected + count - 1) % count;
                    break;

                case SDLK_DOWN:
                    selected = (selected + 1) % count;
                    break;

                case SDLK_RETURN:
                case SDLK_KP_ENTER:
                    return selected;

                case SDLK_ESCAPE:
                    return -1;

                default:
                    break;
                }
            }

            // Наведение мыши
            if (event.type == SDL_MOUSEMOTION) {

                SDL_Point mouse = {
                  event.motion.x,
                  event.motion.y
                };

                for (int i = 0; i < count; i++) {
                    if (SDL_PointInRect(&mouse, &rects[i])) {
                        selected = i;
                    }
                }
            }

            // Нажатие мышью
            if (event.type == SDL_MOUSEBUTTONDOWN &&
                event.button.button == SDL_BUTTON_LEFT) {

                SDL_Point mouse = {
                  event.button.x,
                  event.button.y
                };

                for (int i = 0; i < count; i++) {
                    if (SDL_PointInRect(&mouse, &rects[i])) {
                        return i;
                    }
                }
            }
        }

        // Фон
        SDL_SetRenderDrawColor(
            game.renderer, 37, 58, 35, 255
        );

        SDL_RenderClear(game.renderer);

        if (game.bgTexture != nullptr) {
            SDL_RenderCopy(
                game.renderer, game.bgTexture,
                nullptr, nullptr
            );
        }

        // Центральная панель
        SDL_SetRenderDrawColor(
            game.renderer, 23, 45, 28, 255
        );

        SDL_RenderFillRect(game.renderer, &panel);

        SDL_SetRenderDrawColor(
            game.renderer, 179, 187, 105, 255
        );

        SDL_RenderDrawRect(game.renderer, &panel);

        // Заголовок меню
        DrawText(
            game.renderer, title,
            centerX, panel.y + 37, width - 35, 5
        );

        // Дополнительные надписи
        for (int i = 0; i < lineCount; i++) {
            DrawText(
                game.renderer, lines[i],
                centerX, panel.y + 79 + i * 27,
                width - 35, 2
            );
        }

        // Отрисовка кнопок
        for (int i = 0; i < count; i++) {

            if (i == selected) {
                SDL_SetRenderDrawColor(
                    game.renderer, 102, 143, 50, 255
                );
            }
            else {
                SDL_SetRenderDrawColor(
                    game.renderer, 52, 77, 45, 255
                );
            }

            SDL_RenderFillRect(game.renderer, &rects[i]);

            SDL_SetRenderDrawColor(
                game.renderer, 153, 171, 90, 255
            );

            SDL_RenderDrawRect(game.renderer, &rects[i]);

            DrawText(
                game.renderer, buttons[i],
                centerX,
                rects[i].y + rects[i].h / 2,
                rects[i].w - 20, 3
            );
        }

        DrawText(
            game.renderer, L"СТРЕЛКИ - ENTER",
            centerX, panel.y + height - 18,
            width - 24, 2
        );

        SDL_RenderPresent(game.renderer);
        SDL_Delay(16);
    }

    return -2;
}
// Настройки игры
bool ShowSettings(Game& game) {

    while (game.running) {

        bool fullscreen =
            (SDL_GetWindowFlags(game.window) &
                SDL_WINDOW_FULLSCREEN) != 0;

        int choice = Choose(game, L"НАСТРОЙКИ", {
          fullscreen
            ? L"ПОЛНЫЙ ЭКРАН - ВКЛ"
            : L"ПОЛНЫЙ ЭКРАН - ВЫКЛ",
          L"НАЗАД"
            });

        if (choice == -2) {
            return false;
        }

        if (choice != 0) {
            return true;
        }

        if (SDL_SetWindowFullscreen(
            game.window,
            fullscreen ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP
        ) != 0) {
            SDL_Log("%s", SDL_GetError());
        }
    }

    return false;
}

// Подтверждение выхода
bool ConfirmExit(Game& game) {

    int choice = Choose(game, L"ВЫЙТИ ИЗ ИГРЫ?", {
      L"НЕТ",
      L"ДА"
        });

    return choice == 1 || choice == -2;
}
MenuAction ShowMainMenu(Game& game) {

    while (game.running) {

        int choice = Choose(game, L"LEAFBOUND", {
          L"ИГРАТЬ",
          L"УПРАВЛЕНИЕ",
          L"НАСТРОЙКИ",
          L"ВЫХОД"
            });

        if (choice == 0) {
            return MenuAction::Play;
        }

        if (choice == 1) {

            int back = Choose(game, L"УПРАВЛЕНИЕ", {
              L"НАЗАД"
                }, {
                  L"СТРЕЛКИ - ВЫБОР",
                  L"ENTER - ПОДТВЕРДИТЬ",
                  L"ESC - ПАУЗА"
                });

                if (back == -2) {
                    return MenuAction::Exit;
                }
        }

        if (choice == 2 && !ShowSettings(game)) {
            return MenuAction::Exit;
        }

        if (choice == -2) {
            return MenuAction::Exit;
        }

        if ((choice == 3 || choice == -1) &&
            ConfirmExit(game)) {
            return MenuAction::Exit;
        }
    }

    return MenuAction::Exit;
}
MenuAction ShowPauseMenu(Game& game) {

    while (game.running) {

        int choice = Choose(game, L"ПАУЗА", {
          L"ПРОДОЛЖИТЬ",
          L"НАЧАТЬ ЗАНОВО",
          L"ГЛАВНОЕ МЕНЮ",
          L"ВЫХОД ИЗ ИГРЫ"
            });

        if (choice == 0 || choice == -1) {
            return MenuAction::Continue;
        }

        if (choice == 1) {
            return MenuAction::Restart;
        }

        if (choice == 2) {
            return MenuAction::MainMenu;
        }

        if (choice == -2 ||
            (choice == 3 && ConfirmExit(game))) {
            return MenuAction::Exit;
        }
    }

    return MenuAction::Exit;
}
MenuAction ShowGameOver(Game& game) {

    int choice = Choose(game, L"ИГРА ОКОНЧЕНА", {
      L"ПОВТОРИТЬ",
      L"ГЛАВНОЕ МЕНЮ",
      L"ВЫХОД"
        }, {
          L"ПОПРОБУЙ ЕЩЁ РАЗ"
        });

        if (choice == 0) {
            return MenuAction::Restart;
        }

        if (choice == 1 || choice == -1) {
            return MenuAction::MainMenu;
        }

        return MenuAction::Exit;
}

MenuAction ShowWinMenu(Game& game) {
    int selected = 0;
    const wchar_t* items[3] = { L"ПОВТОРИТЬ", L"ГЛАВНОЕ МЕНЮ", L"ВЫХОД" };
    SDL_Event event;

    while (game.running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) return MenuAction::Exit;
            if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
                switch (event.key.keysym.sym) {
                case SDLK_UP:
                case SDLK_w:
                    selected = (selected + 2) % 3;
                    break;
                case SDLK_DOWN:
                case SDLK_s:
                    selected = (selected + 1) % 3;
                    break;
                case SDLK_RETURN:
                case SDLK_SPACE:
                    if (selected == 0) return MenuAction::Play;
                    if (selected == 1) return MenuAction::MainMenu;
                    return MenuAction::Exit;
                }
            }
        }

        SDL_SetRenderDrawBlendMode(game.renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(game.renderer, 0, 0, 0, 140);
        SDL_RenderFillRect(game.renderer, nullptr);

        SDL_Rect box = { 35, 65, SCREEN_WIDTH - 70, SCREEN_HEIGHT - 130 };
        SDL_SetRenderDrawColor(game.renderer, 18, 52, 34, 245);
        SDL_RenderFillRect(game.renderer, &box);
        SDL_SetRenderDrawColor(game.renderer, 175, 195, 130, 255);
        SDL_RenderDrawRect(game.renderer, &box);

        DrawText(game.renderer, L"ВЫ ПОБЕДИЛИ!", SCREEN_WIDTH / 2, 110, 420, 8);
        DrawText(game.renderer, L"ВСЕ ЗВЁЗДЫ СОБРАНЫ", SCREEN_WIDTH / 2, 155, 290, 4);

        for (int i = 0; i < 3; i++) {
            SDL_Rect btn = { 85, 195 + i * 75, SCREEN_WIDTH - 170, 55 };
            if (i == selected) {
                SDL_SetRenderDrawColor(game.renderer, 115, 155, 65, 255);
                SDL_RenderFillRect(game.renderer, &btn);
            }
            else {
                SDL_SetRenderDrawColor(game.renderer, 35, 75, 48, 255);
                SDL_RenderFillRect(game.renderer, &btn);
            }
            SDL_SetRenderDrawColor(game.renderer, 175, 195, 130, 255);
            SDL_RenderDrawRect(game.renderer, &btn);

            DrawText(game.renderer, items[i], SCREEN_WIDTH / 2, btn.y + 27, 260, 5);
        }

        DrawText(game.renderer, L"СТРЕЛКИ - ENTER", SCREEN_WIDTH / 2, 505, 230, 4);

        SDL_RenderPresent(game.renderer);
        SDL_Delay(16);
    }
    return MenuAction::Exit;
}
