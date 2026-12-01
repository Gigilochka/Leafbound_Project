#pragma once
#include <SDL.h>

struct Game;

// Возможные действия игрока
enum class MenuAction {
	Play,
	Continue,
	Restart,
	MainMenu,
	Exit
};

// Главное меню
MenuAction ShowMainMenu(Game& game);

// Меню паузы
MenuAction ShowPauseMenu(Game& game);

// Экран поражения
MenuAction ShowGameOver(Game& game);

// Экран победы
MenuAction ShowGameOver(Game& game);
MenuAction ShowWinMenu(Game& game);

// Отрисовка текста по центру
void DrawText(SDL_Renderer* renderer,
    const wchar_t* text,
    int centerX, int centerY,
    int maxWidth, int scale);