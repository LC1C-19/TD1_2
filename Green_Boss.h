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
	bool IsAttackHit(Vector2 playerPosition, Vector2 playerHalfSize) const;
	bool TryHitBody(Vector2 attackCenter, Vector2 attackHalfSize, int damage);

private:
	enum class State
	{
		Hover,
		WindShot,
		Tornado,
		Dash,
		RootWarning,
		RootSpike,
		VineWarning,
		VineBind
	};

	static constexpr int kMaxHp = 10;
	static const int kPlantCount = 3;

	int hp_ = kMaxHp;
	bool hasHealedAtHalf_ = false;
	bool hasHealedAtQuarter_ = false;
	bool hasSummonedPlant_ = false;
	int nextAttack_ = 0;
	Vector2 vinePosition_ = {};
	Vector2 rootPosition_ = {};
	Vector2 PlantPositions_[kPlantCount] = {};
	Vector2 GetWindPosition(float speed, float angle) const;

	void DrawVine(const Camera& camera)const;
	void SummonPlants();
	void MoveDash();
	void DrawRoot(const Camera& camera)const;
	void DrawTornado(const Camera& camera)const;
	void DrawPlants(const Camera& camera) const;

	State state_ = State::Hover;
	GameTimer timer_;
	float windAngle_ = 0.0f;
};
