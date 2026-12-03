#pragma once

#include "Boss.h"
#include "GameTimer.h"

class Camera;

class Green :public Boss
{
public:
	Green();

	void Update(Vector2 playerPosition);
	void Draw(const Camera& camera);
	void TakeDamage(int damage);

private:
	enum class State
	{
		Hover,
		WindShot,
		Tornado
	};

	static const int kMaxHp = 10;
	static const int kPlantCount = 3;

	int hp_ = kMaxHp;
	bool hasSummonedPlant_ = false;
	bool nextAttackTornado_ = false;
	Vector2 PlantPositions_[kPlantCount] = {};

	void SummonPlants();
	void DrawTornado(const Camera& camera)const;
	void DrawPlants(const Camera& camera) const;

	State state_ = State::Hover;
	GameTimer timer_;
	float windAngle_ = 0.0f;
};
