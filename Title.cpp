#include "Title.h"

void Title::Initialize()
{
	state_ = MAIN_MENU;
	selectedMode_ = QTE_BEGINNER;


	selectMenu_ = SELECT_TUTORIAL;
	isTutorial_ = false;
	isStart_ = false;
	isExit_ = false;
}

void Title::UpdateMainMenu(const InputManager& input)
{
	// 上入力
	if (input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_UP) ||
		input.IsKeyTrigger(DIK_W))
	{
		switch (selectMenu_)
		{
		case SELECT_TUTORIAL:
			selectMenu_ = SELECT_EXIT;
			break;

		case SELECT_START:
			selectMenu_ = SELECT_TUTORIAL;
			break;

		case SELECT_EXIT:
			selectMenu_ = SELECT_START;
			break;
		}
	}

	// 下入力
	if (input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_DOWN) ||
		input.IsKeyTrigger(DIK_S))
	{
		switch (selectMenu_)
		{
		case SELECT_TUTORIAL:
			selectMenu_ = SELECT_START;
			break;

		case SELECT_START:
			selectMenu_ = SELECT_EXIT;
			break;

		case SELECT_EXIT:
			selectMenu_ = SELECT_TUTORIAL;
			break;
		}
	}



	// 決定入力
	if (input.IsButtonTrigger(XINPUT_GAMEPAD_A) ||
		input.IsKeyTrigger(DIK_SPACE))
	{
		switch (selectMenu_)
		{
		case SELECT_TUTORIAL:
			isTutorial_ = true;
			break;

		case SELECT_START:
			state_ = MODE_SELECT;
			break;

		case SELECT_EXIT:
			isExit_ = true;
			break;
		}
	}
}

void Title::UpdateModeSelect(const InputManager& input)
{
	// 左入力
	if (input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_LEFT) ||
		input.IsKeyTrigger(DIK_A))
	{
		selectedMode_ = QTE_BEGINNER;
	}

	// 右入力
	else if (input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_RIGHT) ||
		input.IsKeyTrigger(DIK_D))
	{
		selectedMode_ = QTE_ADVANCED;
	}
	// 決定入力
	else if (input.IsButtonTrigger(XINPUT_GAMEPAD_A) ||
	   input.IsKeyTrigger(DIK_SPACE))
	{
		isStart_ = true;
	}
	// 戻る入力
	else if (input.IsButtonTrigger(XINPUT_GAMEPAD_B) ||
	   input.IsKeyTrigger(DIK_ESCAPE))
	{
		state_ = MAIN_MENU;
	}
}

void Title::Update(const InputManager& input)
{
	switch (state_)
	{
	case MAIN_MENU:
		UpdateMainMenu(input);
		break;

	case MODE_SELECT:
		UpdateModeSelect(input);
		break;
	}
}




void Title::DrawMainMenu()const
{
	int cursorY = 0;

	switch (selectMenu_)
	{
	case SELECT_TUTORIAL:
		cursorY = 300;
		break;

	case SELECT_START:
		cursorY = 350;
		break;

	case SELECT_EXIT:
		cursorY = 400;
		break;
	}

	Novice::DrawBox(
		580, cursorY,
		10, 10,
		0.0f, WHITE, kFillModeSolid
	);

	Novice::ScreenPrintf(600, 150, "GAME TITLE");

	Novice::ScreenPrintf(600, 300, "HOW TO PLAY");
	Novice::ScreenPrintf(600, 350, "GAME START");
	Novice::ScreenPrintf(600, 400, "EXIT");
}

void Title::DrawModeSelect() const
{
	int cursorX = 0;

	switch (selectedMode_)
	{
	case QTE_BEGINNER:
		cursorX = 350;
		break;

	case QTE_ADVANCED:
		// 上級者側のX座標
		cursorX = 850;
		break;
	}

	// カーソルの描画
	Novice::DrawBox(
		cursorX, 490,
		30, 30, 0.0f, WHITE, kFillModeSolid
	);
	// 文字の描画
	// タイトル
	Novice::ScreenPrintf(550, 150, "SELECT MODE");

	// 初心者
	Novice::ScreenPrintf(350, 330, "BEGINNER");
	Novice::ScreenPrintf(330, 380, "BUTTON COMMAND");

	// 上級者
	Novice::ScreenPrintf(850, 330, "ADVANCED");
	Novice::ScreenPrintf(830, 380, "STICK COMMAND");

	// 操作説明
	Novice::ScreenPrintf(500, 600, "A : SELECT");
	Novice::ScreenPrintf(700, 600, "B : BACK");

}


void Title::Draw() const
{
	switch (state_)
	{
	case MAIN_MENU:
		DrawMainMenu();
		break;

	case MODE_SELECT:
		DrawModeSelect();
		break;
	}
}


bool Title::isTutorial()const
{
	return isTutorial_;
}

bool Title::isStart()const
{
	return isStart_;
}

bool Title::isExit()const
{
	return isExit_;
}

QTEMode Title::GetMode()const
{
	return selectedMode_;
}