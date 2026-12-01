#include "Green.h"
#include "Camera.h"

#include <Novice.h>
#include <cmath>

namespace {
	const int kHoverFrames = 120;
	const int kWindFrames = 45;
	const float kWindSpeed = 6.0f;
	const float kWindSpread = 0.25f;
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
			state_ = State::WindShot;
			timer_.Start(kWindFrames);
			break;
		}
		case State::WindShot:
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

