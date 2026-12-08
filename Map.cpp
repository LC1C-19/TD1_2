#include "Map.h"
#include "Camera.h"
#include "GameSprites.h"
#include <Novice.h>
#include <cmath>

namespace {
	// PlayMap.png 上での階段の足元と、建物画像内での階段の位置。
	constexpr Vector2 kPinkStairs{ 1016.0f, 136.0f };
	constexpr Vector2 kBlueStairs{ 1030.0f, 581.0f };
	constexpr Vector2 kGreenStairs{ 189.0f, 581.0f };
	constexpr Vector2 kStairOffset{ 32.0f, 114.0f };
	constexpr Vector2 kGreenStairOffset{ 96.0f, 119.0f };
	constexpr Vector2 kEntranceHalfSize{ 15.0f, 11.0f };

	Vector2 PlayMapToWorld(Vector2 imagePosition) {
		const float scaleX = static_cast<float>(Map::GetWidth()) /
			static_cast<float>(GameSprites::playMap.frameWidth);
		const float scaleY = static_cast<float>(Map::GetHeight()) /
			static_cast<float>(GameSprites::playMap.frameHeight);
		return { imagePosition.x * scaleX, imagePosition.y * scaleY };
	}

	void DrawEntrance(
		const Camera& camera, const GameSprites::Sprite& sprite,
		Vector2 stairs, Vector2 stairOffset
	) {
		const Vector2 size = {
			static_cast<float>(sprite.frameWidth),
			static_cast<float>(sprite.frameHeight)
		};
		const Vector2 center = {
			stairs.x - stairOffset.x + size.x * 0.5f,
			stairs.y - stairOffset.y + size.y * 0.5f
		};

		sprite.Draw(camera.WorldToScreen(PlayMapToWorld(center)), PlayMapToWorld(size));
	}

	bool IsAtEntrance(Vector2 position, Vector2 stairs) {
		const Vector2 center = PlayMapToWorld(stairs);
		const Vector2 halfSize = PlayMapToWorld(kEntranceHalfSize);
		return std::abs(position.x - center.x) <= halfSize.x &&
			   std::abs(position.y - center.y) <= halfSize.y;
	}
}

void Map::Initialize()
{
	pinkMapTexture_ = Novice::LoadTexture("./Resources/Images/PinkMap.png");

	for (int y = 0; y < kMapHeight; y++)
	{
		for (int x = 0; x < kMapWidth; x++)
		{
			if (x == 0 || x == kMapWidth - 1 ||
				y == 0 || y == kMapHeight - 1)
			{
				tiles_[y][x] = TILE_WALL;
			}
			else
			{
				tiles_[y][x] = TILE_FLOOR;
			}
		}
	}
}

void Map::DrawPlay(
	const Camera& camera, bool pinkDefeated, bool blueDefeated, bool greenDefeated
) const {
	const Vector2 size = {
		static_cast<float>(GetWidth()), static_cast<float>(GetHeight())
	};
	const Vector2 center = { size.x * 0.5f, size.y * 0.5f };
	GameSprites::playMap.Draw(camera.WorldToScreen(center), size);

	DrawEntrance(
		camera, pinkDefeated ? GameSprites::pinkEntranceCleared : GameSprites::pinkEntrance,
		kPinkStairs, kStairOffset
	);
	DrawEntrance(
		camera, blueDefeated ? GameSprites::blueEntranceCleared : GameSprites::blueEntrance,
		kBlueStairs, kStairOffset
	);
	DrawEntrance(
		camera, greenDefeated ? GameSprites::greenEntranceCleared : GameSprites::greenEntrance,
		kGreenStairs, kGreenStairOffset
	);
}

bool Map::IsAtPinkEntrance(Vector2 position) const {
	return IsAtEntrance(position, kPinkStairs);
}

bool Map::IsAtBlueEntrance(Vector2 position) const {
	return IsAtEntrance(position, kBlueStairs);
}

bool Map::IsAtGreenEntrance(Vector2 position) const {
	return IsAtEntrance(position, kGreenStairs);
}

void Map::Draw(const Camera& camera) const
{
	for (int y = 0; y < kMapHeight; y++)
	{
		for (int x = 0; x < kMapWidth; x++)
		{
			Vector2 worldPos = {
				static_cast<float>(x * kTileSize),
				static_cast<float>(y * kTileSize)
			};

			Vector2 screenPos =
				camera.WorldToScreen(worldPos);

			// 画面外のマップチップは描画しない
			if (screenPos.x < -kTileSize ||
				screenPos.x >= 1280 ||
				screenPos.y < -kTileSize ||
				screenPos.y >= 720)
			{
				continue;
			}

			int texture = floorTexture_;

			if (tiles_[y][x] == TILE_WALL)
			{
				texture = wallTexture_;
			}

			Novice::DrawSprite(
				static_cast<int>(screenPos.x),
				static_cast<int>(screenPos.y),
				texture,
				1.0f,
				1.0f,
				0.0f,
				WHITE
			);
		}
	}
}
void Map::DrawBoss(const Camera& camera) const
{
	for (int y = 0; y < kBossMapHeight; y++)
	{
		for (int x = 0; x < kBossMapWidth; x++)
		{
			Vector2 worldPos = {
				static_cast<float>(x * kTileSize),
				static_cast<float>(y * kTileSize)
			};

			Vector2 screenPos =
				camera.WorldToScreen(worldPos);

			// 画面外のマップチップは描画しない
			if (screenPos.x < -kTileSize ||
				screenPos.x >= 1280 ||
				screenPos.y < -kTileSize ||
				screenPos.y >= 720)
			{
				continue;
			}

			int texture = floorTexture_;

			if (tiles_[y][x] == TILE_WALL)
			{
				texture = wallTexture_;
			}

			Novice::DrawSprite(
				static_cast<int>(screenPos.x),
				static_cast<int>(screenPos.y),
				texture,
				1.0f,
				1.0f,
				0.0f,
				WHITE
			);
		}
	}
}


void Map::DrawPinkBoss(const Camera& camera) const {
	const Vector2 screen = camera.WorldToScreen({ 0.0f,0.0f });
	Novice::DrawSprite(
		static_cast<int>(screen.x),
		static_cast<int>(screen.y),
		pinkMapTexture_,
		static_cast<float>(GetBossWidth()) / 1280.0f,
		static_cast<float>(GetBossHeight()) / 720.0f,
		0.0f, WHITE
	);
}
bool Map::IsWall(int x, int y) const
{
	// マップ外は壁として扱う
	if (x < 0 || x >= kMapWidth ||
		y < 0 || y >= kMapHeight)
	{
		return true;
	}

	return tiles_[y][x] == TILE_WALL;
}

bool Map::IsWallAt(float worldX, float worldY) const
{
	// マップ外は壁として扱う
	if (worldX < 0.0f || worldY < 0.0f)
	{
		return true;
	}

	int tileX = static_cast<int>(worldX) / kTileSize;
	int tileY = static_cast<int>(worldY) / kTileSize;

	return IsWall(tileX, tileY);
}

int Map::GetWidth()
{
	return kMapWidth * kTileSize;
}

int Map::GetHeight()
{
	return kMapHeight * kTileSize;
}

void Map::Debug(const Camera& camera) const
{
	for (int y = 0; y < kMapHeight; y++)
	{
		for (int x = 0; x < kMapWidth; x++)
		{
			Vector2 worldPos = {
				static_cast<float>(x * kTileSize),
				static_cast<float>(y * kTileSize)
			};

			Vector2 screenPos = camera.WorldToScreen(worldPos);

			// 画面外は描画しない
			if (screenPos.x < -kTileSize ||
				screenPos.x >= 1280 ||
				screenPos.y < -kTileSize ||
				screenPos.y >= 720)
			{
				continue;
			}

			// 交互に色を変える
			unsigned int color;

			if ((x + y) % 2 == 0)
			{
				color = 0x555555FF;
			}
			else
			{
				color = 0x888888FF;
			}

			Novice::DrawBox(
				static_cast<int>(screenPos.x),
				static_cast<int>(screenPos.y),
				kTileSize,
				kTileSize,
				0.0f,
				color,
				kFillModeSolid
			);
		}
	}
}

int Map::GetBossHeight()
{
	return kBossMapHeight * kTileSize;
}
int Map::GetBossWidth()
{
	return kBossMapWidth * kTileSize;
}



void Map::DebugBoss(const Camera& camera) const
{
	for (int y = 0; y < kBossMapHeight; y++)
	{
		for (int x = 0; x < kBossMapWidth; x++)
		{
			Vector2 worldPos = {
				static_cast<float>(x * kTileSize),
				static_cast<float>(y * kTileSize)
			};

			Vector2 screenPos = camera.WorldToScreen(worldPos);

			// 画面外は描画しない
			if (screenPos.x < -kTileSize ||
				screenPos.x >= 1280 ||
				screenPos.y < -kTileSize ||
				screenPos.y >= 720)
			{
				continue;
			}

			// 交互に色を変える
			unsigned int color;

			if ((x + y) % 2 == 0)
			{
				color = 0x555555FF;
			}
			else
			{
				color = 0x888888FF;
			}

			Novice::DrawBox(
				static_cast<int>(screenPos.x),
				static_cast<int>(screenPos.y),
				kTileSize,
				kTileSize,
				0.0f,
				color,
				kFillModeSolid
			);
		}
	}
}