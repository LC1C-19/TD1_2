#include "Title.h"

void Title::Initialize()
{
	selectMenu_ = SELECT_TUTORIAL;
	isTutorial_ = false;
	isStart_ = false;
	isExit_ = false;
}

void Title::Update(const InputManager& input)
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
			isStart_ = true;
			break;

		case SELECT_EXIT:
			isExit_ = true;
			break;
		}
	}
}