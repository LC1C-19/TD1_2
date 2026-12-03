#pragma once
#include"inputManager.h"

enum Select
{
	SELECT_START,
	SELECT_EXIT,
};


class Title
{
public:
	void Initialize();
	void Update(const InputManager& input);
	void Draw()const;

	bool isStart()const;
	bool isExit()const;

private:
	int selectMenu_;
	bool isStart_;
	bool isExit_;

};

