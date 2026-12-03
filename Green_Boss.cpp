#include "Green_Boss.h"
#include "Camera.h"

#include <Novice.h>
#include <cmath>
#include <algorithm>

namespace {
	const int kHoverFrames = 120;
	const int kWindFrames = 45;
	const float kWindSpeed = 6.0f;
	const float kWindSpread = 0.25f;
	const int kTornadoFrames = 100;
	const float kTornadoSpeed = 3.0f;
}

Green::Green() {
	timer_.Start(kHoverFrames);
}

void Green::Update(Vector2 playerPosition) {
	timer_.Update();

	if (timer_.IsFinished()) {
		switch (state_)
		{
		case State::Hover:
		{
			const Vector2 origin = GetPosition();
			windAngle_ = std::atan2(
				playerPosition.y - origin.y,
				playerPosition.x - origin.x
			);
			if (nextAttackTornado_) {
				state_ = State::Tornado;
				timer_.Start(kTornadoFrames);
			} else {
				state_ = State::WindShot;
				timer_.Start(kWindFrames);
			}
			nextAttackTornado_ = !nextAttackTornado_;
			break;
		}
		case State::WindShot:
			state_ = State::Hover;
			timer_.Start(kHoverFrames);
			break;
		case State::Tornado:
			state_ = State::Hover;
			timer_.Start(kHoverFrames);
			break;
		}
	}

	//発射中はワープや全方位を止める
	Boss::Update(state_ == State::Hover);
}

void Green::Draw(const Camera& camera) {
	Boss::Draw(camera);
	if (state_ == State::Hover) {
		return;
	}
	if (state_ == State::Tornado) {
		DrawTornado(camera);
		return;
	}

	const Vector2 origin = GetPosition();
	const Vector2 screenOrigi = camera.WorldToScreen(origin);
	const float distance = kWindSpeed * static_cast<float>(timer_.GetElapsed());

	for (int lane = -1;lane <= 1;++lane) {
		const float angle = windAngle_ + kWindSpread * static_cast<float>(lane);
		const Vector2 screen = camera.WorldToScreen({
			origin.x + std::cos(angle) * distance,
			origin.y + std::sin(angle) * distance
			});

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
	const float distance = kTornadoSpeed * static_cast<float>(elapsed);
	const Vector2 origin = GetPosition();

	const Vector2 screen = camera.WorldToScreen({
		origin.x + std::cos(windAngle_) * distance,
		origin.y + std::sin(windAngle_) * distance
		});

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