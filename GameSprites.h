#pragma once

#include <cmath>
#include <Novice.h>
#include "Vector2.h"

namespace GameSprites {
	struct Sprite {
		const char* path;
		int frameWidth;
		int frameHeight;
		int frameCount = 1;
		int texture = -1;

		void Draw(
			Vector2 center, Vector2 size, float angle = 0.0f,
			int frame = 0, unsigned int color = WHITE
		) const {
			const float halfWidth = size.x * 0.5f;
			const float halfHeight = size.y * 0.5f;
			const float cosAngle = std::cos(angle);
			const float sinAngle = std::sin(angle);
			const Vector2 right = { halfWidth * cosAngle, halfWidth * sinAngle };
			const Vector2 down = { -halfHeight * sinAngle, halfHeight * cosAngle };

			Novice::DrawQuad(
				static_cast<int>(center.x - right.x - down.x),
				static_cast<int>(center.y - right.y - down.y),
				static_cast<int>(center.x + right.x - down.x),
				static_cast<int>(center.y + right.y - down.y),
				static_cast<int>(center.x - right.x + down.x),
				static_cast<int>(center.y - right.y + down.y),
				static_cast<int>(center.x + right.x + down.x),
				static_cast<int>(center.y + right.y + down.y),
				(frame % frameCount) * frameWidth, 0,
				frameWidth, frameHeight, texture, color
			);
		}
	};

	inline Sprite rock{ "./Resources/Images/rock.png", 32, 32 };
	inline Sprite pinkBoss{ "./Resources/Images/pinkBoss.png", 64, 64, 6 };
	inline Sprite playMap{ "./Resources/Images/PlayMap.png", 1280, 720 };
	inline Sprite pinkEntrance{ "./Resources/Images/pinkEntrance.png", 128, 128 };
	inline Sprite pinkEntranceCleared{ "./Resources/Images/pinkclearAfter.png", 128, 128 };
	inline Sprite blueEntrance{ "./Resources/Images/BlueEntrance.png", 128, 128 };
	inline Sprite blueEntranceCleared{ "./Resources/Images/BlueClaerAfter.png", 128, 128 };
	inline Sprite greenEntrance{ "./Resources/Images/Greenentrance.png", 128, 128 };
	inline Sprite greenEntranceCleared{ "./Resources/Images/GreenClearAfter.png", 128, 128 };
	inline Sprite gameOverRetry{ "./Resources/Images/GameOver_RETRY.png", 1280, 720 };
	inline Sprite gameOverTitle{ "./Resources/Images/GameOver_Title.png", 1280, 720 };
	inline Sprite fire{ "./Resources/Images/fire.png", 64, 64, 3 };
	inline Sprite flyMagma{ "./Resources/Images/flyMagma.png", 32, 32, 2 };
	inline Sprite landingMagma{ "./Resources/Images/landingMagma.png", 32, 32, 2 };
	inline Sprite barrierObject{ "./Resources/Images/barrierObject.png", 48, 48 };
	inline Sprite windBullet{ "./Resources/Images/WindBullet.png", 32, 32 };
	inline Sprite windBlade{ "./Resources/Images/WindBlade.png", 32, 32 };
	inline Sprite tornado{ "./Resources/Images/tornado.png", 64, 64, 2 };
	inline Sprite enemyBullet{ "./Resources/Images/enemyBullett.png", 32, 32 };
	inline Sprite playerBullet{ "./Resources/Images/hadoukent.png", 32, 32 };
	inline Sprite practiceDummy{ "./Resources/Images/kakasi.png", 64, 64 };
	inline Sprite qtePanel{ "./Resources/Images/Qte.png", 350, 175 };
	inline Sprite commandArrow{ "./Resources/Images/commandArrow.png", 32, 32 };
	inline Sprite buttonA{ "./Resources/Images/button_A.png", 32, 32 };
	inline Sprite buttonB{ "./Resources/Images/button_B.png", 32, 32 };
	inline Sprite buttonX{ "./Resources/Images/button_X.png", 32, 32 };
	inline Sprite buttonY{ "./Resources/Images/button_Y.png", 32, 32 };
	inline Sprite keyI{ "./Resources/Images/keyboard_I.png", 32, 32 };
	inline Sprite keyJ{ "./Resources/Images/keyboard_J.png", 32, 32 };
	inline Sprite keyK{ "./Resources/Images/keyboard_K.png", 32, 32 };
	inline Sprite keyL{ "./Resources/Images/keyboard_L.png", 32, 32 };

	inline void Load() {
		Sprite* sprites[] = {
			&rock, &fire, &flyMagma, &landingMagma, &barrierObject,
			&windBullet, &windBlade, &tornado, &enemyBullet, &playerBullet,
			&practiceDummy, &qtePanel, &commandArrow, &buttonA, &buttonB, &buttonX, &buttonY,
			&keyI, &keyJ, &keyK, &keyL, &pinkBoss,
			&playMap, &pinkEntrance, &pinkEntranceCleared, &blueEntrance, &blueEntranceCleared,
			&greenEntrance, &greenEntranceCleared, &gameOverRetry, &gameOverTitle
		};

		for (Sprite* sprite : sprites) {
			sprite->texture = Novice::LoadTexture(sprite->path);
		}
	}
}
