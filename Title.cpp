#include "Title.h"

void Title::LoadResources() {
	backgroundTextuer_ = Novice::LoadTexture("./Resources/Images/Title.png");
	menuTextures_[SELECT_TUTORIAL] =
		Novice::LoadTexture("./Resources/Images/PinkMap.png");
}

void Title::Initialize()
{
	state_ = MAIN_MENU;
	selectedMode_ = QTE_BEGINNER;


	selectMenu_ = SELECT_START;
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
		case SELECT_START:
			selectMenu_ = SELECT_EXIT;
			break;

		case SELECT_TUTORIAL:
			selectMenu_ = SELECT_START;
			break;

		case SELECT_EXIT:
			selectMenu_ = SELECT_TUTORIAL;
			break;
		}
	}

	// 下入力
	if (input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_DOWN) ||
		input.IsKeyTrigger(DIK_S))
	{
		switch (selectMenu_)
		{
		case SELECT_START:
			selectMenu_ = SELECT_TUTORIAL;
			break;

		case SELECT_TUTORIAL:
			selectMenu_ = SELECT_EXIT;
			break;

		case SELECT_EXIT:
			selectMenu_ = SELECT_START;
			break;
		}
	}



	// 決定入力
	if (input.IsButtonTrigger(XINPUT_GAMEPAD_A) ||
		input.IsKeyTrigger(DIK_SPACE))
	{
		switch (selectMenu_)
		{
		case SELECT_START:
			state_ = MODE_SELECT;
			break;
		case SELECT_TUTORIAL:
			isTutorial_ = true;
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
	int cursorY = 363;

	switch (selectMenu_)
	{
	case SELECT_START:
		cursorY = 363;
		break;
	case SELECT_TUTORIAL:
		cursorY = 435;
		break;
	case SELECT_EXIT:
		cursorY = 511;
		break;
	}

	Novice::DrawBox(
		105, cursorY,
		10, 10,
		0.0f, WHITE, kFillModeSolid
	);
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
	if (backgroundTextuer_ >= 0) {
		Novice::DrawSprite(0, 0, backgroundTextuer_, 1.0f, 1.0f, 0.0f, WHITE);
	}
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


void Title::DrawTutorialBackground() const
{
	const int texture = menuTextures_[SELECT_TUTORIAL];
	if (texture >= 0) {
		Novice::DrawSprite(0, 0, texture, 1.0f, 1.0f, 0.0f, WHITE);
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