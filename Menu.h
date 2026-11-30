#pragma once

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