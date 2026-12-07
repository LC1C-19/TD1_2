#include "Green_Boss.h"
#include "Camera.h"
#include "Collision.h"

#include <Novice.h>
#include <cmath>
#include <algorithm>

namespace {
	const int kHoverFrames = 120;
	const int kWindFrames = 45;
	const int kDashFrames = 36;
	const float kDashSpeed = 14.0f;
	const float kWindSpeed = 6.0f;
	const float kWindSpread = 0.25f;
	const int kTornadoFrames = 100;
	const float kTornadoSpeed = 3.0f;
	const int kRootWarningFrames = 36;
	const int kRootSpikeFrames = 24;
	const int kVineWarningFrames = 36;
	const int kVineBindFrames = 30;
	const int kVineRadiusX = 36;
	const int kVineRadiusY = 24;
}

Green::Green() {
	timer_.Start(kHoverFrames);
}

void Green::Update(Vector2 playerPosition) {
	if (state_ == State::Dash) {
		MoveDash();
	}

	timer_.Update();

	if (timer_.IsFinished()) {
		switch (state_) {
		case State::Hover:
		{
			const Vector2 origin = GetPosition();
			windAngle_ = std::atan2(
				playerPosition.y - origin.y,
				playerPosition.x - origin.x
			);

			switch (nextAttack_) {
			case 0:
				state_ = State::WindShot;
				timer_.Start(kWindFrames);
				break;
			case 1:
				state_ = State::Tornado;
				timer_.Start(kTornadoFrames);
				break;
			case 2:
				state_ = State::Dash;
				timer_.Start(kDashFrames);
				break;
			case 3:
				rootPosition_ = playerPosition;
				state_ = State::RootWarning;
				timer_.Start(kRootWarningFrames);
				break;
			case 4:
				vinePosition_ = playerPosition;
				state_ = State::VineWarning;
				timer_.Start(kVineWarningFrames);
				break;
			}
			nextAttack_ = (nextAttack_ + 1) % 4;
			break;
		}
		case State::RootWarning:
			state_ = State::RootSpike;
			timer_.Start(kRootSpikeFrames);
			break;

		case State::WindShot:
		case State::Tornado:
		case State::Dash:
		case State::RootSpike:
		case State::VineWarning:
			state_ = State::VineBind;
			timer_.Start(kVineBindFrames);
			break;
		case State::VineBind:
			state_ = State::Hover;
			timer_.Start(kHoverFrames);
			break;
		}
	}
	const bool isHovering = state_ == State::Hover;
	Boss::Update(isHovering,isHovering);
}

void Green::Draw(const Camera& camera) {
	DrawPlants(camera);
	Boss::Draw(camera);
	if (state_ == State::Hover) {
		return;
	}
	if (state_ == State::Tornado) {
		DrawTornado(camera);
		return;
	}
	if (state_ == State::RootWarning || state_ == State::RootSpike) {
		DrawRoot(camera);
		return;
	}
	if (state_ == State::VineWarning || state_ == State::VineBind) {
		DrawVine(camera);
		return;
	}
	if (state_ != State::WindShot) {
		return;
	}

	for (int lane = -1;lane <= 1;++lane) {
		const float angle = windAngle_ + kWindSpread * static_cast<float>(lane);
		const Vector2 screen = camera.WorldToScreen(
			GetWindPosition(kWindSpeed, angle)
		);

		Novice::DrawEllipse(
			static_cast<int>(screen.x), static_cast<int>(screen.y),
			18, 18, 0.0f, 0x66FFDDAA, kFillModeWireFrame
		);
	}
}

void Green::TakeDamage(int damage) {
	if (damage <= 0 || hp_ <= 0) {
		return;
	}
	hp_ = damage >= hp_ ? 0 : hp_ - damage;

	//hpが半分以下になったとき、戦闘中に1度だけ召喚する
	if (hp_ > 0 && hp_ <= kMaxHp / 2 && !hasSummonedPlant_) {
		SummonPlants();
	}
	if (hp_ <= 0) {
		return;
	}
	const int kHealAmount = 2;
	int healAmount = 0;
	if (!hasHealedAtHalf_ && hp_ <= kMaxHp / 2) {
		hasHealedAtHalf_ = true;
		healAmount += kHealAmount;
	}
	if (!hasHealedAtQuarter_ && hp_ <= kMaxHp / 4) {
		hasHealedAtQuarter_ = true;
		healAmount += kHealAmount;
	}
	hp_ = (std::min)(hp_ + healAmount, kMaxHp);
}

bool Green::TryHitBody(
	Vector2 attackCenter, Vector2 attackHalfSize, int damage
) {
	if (hp_ <= 0 || damage <= 0) {
		return false;
	}
	if (!collision::IntersectsBoxEllipse(
		attackCenter, attackHalfSize, GetPosition(), { 30.0f,30.0f })) {
		return false;
	}
	TakeDamage(damage);
	return true;
}

void Green::SummonPlants() {
	const float kMargin = 48.0f;
	const float kMapWidthPx = kBossMapWidth * kTileSize;
	const float kMapHeightPx = kBossMapHeight * kTileSize;

	const Vector2 origin = GetPosition();

	for (int i = 0;i < kPlantCount;i++) {
		const float offsetX = static_cast<float>(i - 1) * 110.0f;
		const float offsetY = i == 1 ? 140.0f : 70.0f;

		PlantPositions_[i] = {
			std::clamp(origin.x + offsetX,kMargin,kMapWidthPx - kMargin),
			std::clamp(origin.y + offsetY,kMargin,kMapHeightPx - kMargin)
		};
	}
	hasSummonedPlant_ = true;
}

void Green::MoveDash() {
	const float margin = 30.0f;
	const float maxX = kBossMapWidth * kTileSize - margin;
	const float maxY = kBossMapHeight * kTileSize - margin;

	Vector2 position = GetPosition();
	position.x = std::clamp(
		position.x + std::cos(windAngle_) * kDashSpeed, margin, maxX
	);
	position.y = std::clamp(
		position.y + std::sin(windAngle_) * kDashSpeed, margin, maxY
	);
	SetPosition(position);
}

Vector2 Green::GetWindPosition(float speed, float angle) const {
	const Vector2 origin = GetPosition();
	const float distance = speed * static_cast<float>(timer_.GetElapsed());

	return {
		origin.x + std::cos(angle) * distance,
		origin.y + std::sin(angle) * distance
	};
}
bool Green::IsAttackHit(Vector2 playerPosition, Vector2 playerHalfSize)const {
	switch (state_) {
	case State::WindShot:
		for (int lane = -1;lane <= 1;++lane) {
			const float angle = windAngle_
				+ kWindSpeed * static_cast<float>(lane);

			if (collision::IntersectsBoxEllipse(
				playerPosition, playerHalfSize,
				GetWindPosition(kWindSpeed, angle), { 18.0f,18.0f })) {
				return true;
			}
		}
		return false;
	case State::Tornado:
		return collision::IntersectsBoxEllipse(
			playerPosition, playerHalfSize,
			GetWindPosition(kTornadoSpeed, windAngle_), { 32.0f,18.0f }
		);

	case State::Dash:
		return collision::IntersectsBoxEllipse(
			playerPosition, playerHalfSize, GetPosition(), { 30.0f,30.0f }
		);
	case State::RootSpike:
		return collision::IntersectsBoxEllipse(
			playerPosition, playerHalfSize, rootPosition_, { 42.0f,26.0f }
		);
	case State::Hover:
	case State::RootWarning:
		return false;
	case State::VineBind:
		return collision::IntersectsBoxEllipse(
			playerPosition, playerHalfSize, vinePosition_,
			{ kVineRadiusX,kVineRadiusY }
		);
	}
	return false;
}

void Green::DrawPlants(const Camera& camera) const {
	if (!hasSummonedPlant_) {
		return;
	}
	for (const Vector2& position : PlantPositions_) {
		const Vector2 screen = camera.WorldToScreen(position);
		const int x = static_cast<int>(screen.x);
		const int y = static_cast<int>(screen.y);

		Novice::DrawEllipse(x, y, 18, 12, -0.5f, 0x44BB55FF, kFillModeSolid);
		Novice::DrawEllipse(x + 9, y - 8, 15, 9, 0.5f, 0x88EE66FF, kFillModeSolid);
	}
}
void Green::DrawTornado(const Camera& camera)const {
	const int elapsed = timer_.GetElapsed();

	const Vector2 screen = camera.WorldToScreen(
		GetWindPosition(kTornadoSpeed, windAngle_)
	);

	const int x = static_cast<int>(screen.x);
	const int y = static_cast<int>(screen.y);

	for (int ring = 0;ring < 7;++ring) {
		const float phase = static_cast<float>(elapsed) * 0.25f
			+ static_cast<float>(ring) * 0.8f;
		const int sway = static_cast<int>(std::sin(phase) * (3.0f + ring));
		const int width = 12 + ring * 5;

		Novice::DrawEllipse(
			x + sway, y - ring * 8,

			width, 7, 0.0f,
			ring % 2 == 0 ? 0x88FFCCFF : 0xCCFFEEFF,
			kFillModeWireFrame
		);
	}
}
void Green::DrawRoot(const Camera& camera) const {
	const Vector2 screen = camera.WorldToScreen(rootPosition_);
	const int x = static_cast<int>(screen.x);
	const int y = static_cast<int>(screen.y);

	if (state_ == State::RootWarning) {
		Novice::DrawEllipse(
			x, y, 42, 26, 0.0f, 0xAAFF55FF, kFillModeWireFrame
		);
		return;
	}

	Novice::DrawEllipse(
		x, y, 42, 26, 0.0f, 0x386B30FF, kFillModeSolid
	);

	const int height = (std::min)(timer_.GetElapsed() + 1, 6) * 12;
	for (int root = -1;root <= 1;++root) {
		const int rootHeight = root == 0 ? height : height * 2 / 3;
		Novice::DrawEllipse(
			x + root * 22, y - rootHeight / 2,
			9, rootHeight / 2, 0.0f, 0x79BF42FF, kFillModeSolid
		);
	}
}
void Green::DrawVine(const Camera& camera)const {
	const Vector2 screen = camera.WorldToScreen(vinePosition_);
	const int x = static_cast<int>(screen.x);
	const int y = static_cast<int>(screen.y);

	Novice::DrawEllipse(
		x, y, kVineRadiusX, kVineRadiusY,
		0.0f, 0x99EE55FF, kFillModeWireFrame
	);
	if (state_ == State::VineBind) {
		Novice::DrawEllipse(x, y, 30, 7, 0.7f, 0x44BB44FF, kFillModeSolid);
		Novice::DrawEllipse(x, y, 30, 7, -0.7f, 0x66DD44DD, kFillModeSolid);
	}
}