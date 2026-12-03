#pragma once
#include"inputManager.h"
#include "QTESystem.h"

enum Select
{
	SELECT_TUTORIAL,
	SELECT_START,
	SELECT_EXIT,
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
	bool isTutorial()const;
	bool isStart()const;
	bool isExit()const;

	QTEMode GetMode() const;

private:
	TitleState state_;
	QTEMode selectedMode_;
	Select selectMenu_;
	bool isTutorial_;
	bool isStart_;
	bool isExit_;

	void UpdateMainMenu(const InputManager& input);
	void UpdateModeSelect(const InputManager& input);

	void DrawMainMenu()const;
	void DrawModeSelect()const;

};

