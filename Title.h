#pragma once
#include "InputManager.h"
#include "QTESystem.h"

enum Select
{
	SELECT_START,
	SELECT_TUTORIAL,
	SELECT_EXIT,
	SELECT_COUNT,
};

enum TitleState
{
	MAIN_MENU,
	MODE_SELECT
};

class Title
{
public:
	void Initialize();
	void Update(const InputManager& input);
	void Draw()const;
	void DrawTutorialBackground() const;
	void LoadResources();
	QTEMode GetMode() const;

	bool isTutorial()const;
	bool isStart()const;
	bool isExit()const;

private:
	int selectMenu_;
	int backgroundTextuer_ = -1;
	int modeTexture_ = -1;
	int menuTextures_[SELECT_COUNT] = { -1,-1,-1 };
	bool isTutorial_;
	bool isStart_;
	bool isExit_;

	TitleState state_ = MAIN_MENU;
	QTEMode selectedMode_ = QTE_BEGINNER;

	void UpdateMainMenu(const InputManager& input);
	void UpdateModeSelect(const InputManager& input);

	void DrawMainMenu() const;
	void DrawModeSelect() const;

};

