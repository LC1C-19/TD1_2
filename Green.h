#pragma once

#include "Boss.h"
#include "GameTimer.h"

class Green :public Boss
{
public:
	Green();

	void Update(Vector2 playerPosition);
	void Draw(const Camera& camera);

private:
	enum class State
	{
		Hover,
		WindShot
	};

	State state_ = State::Hover;
	GameTimer timer_;
	float windAngle_ = 0.0f;
};
