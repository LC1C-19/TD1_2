#include <Novice.h>
#include <Xinput.h>
#include <cstdlib>
#include <ctime>

#include "InputManager.h"
#include "Player.h"
#include "Boss.h"
#include "GameConfig.h"
#include "Map.h"
#include "Camera.h"
#include "Pink.h"
#include "BLUE_BOSS.h"
#include "Green_BOSS.h"
#include "QTESystem.h"
#include "Title.h"

#pragma comment(lib, "Xinput.lib")

enum Scene
{
	TITLE,
	PLAY,
	BOSS,
	PINK,
	BLUE_BOSS,
	GREEN_BOSS,
	MENU
};

const char kWindowTitle[] = "LC1C_09_シミズ_イツキ";

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);

	bool isFullScreen = false;

	srand(static_cast<unsigned int>(time(nullptr)));

	// 入力管理
	InputManager input;
	input.Initialize();

	// プレイヤー
	Player player;
	player.Initialize();

	// ボス
	Boss boss;
	Pink pink;
	Blue_Boss blue_boss;
	Green green;

	// マップ
	static Map map;
	map.Initialize();

	// カメラ
	Camera camera;
	camera.Initialize(
		static_cast<float>(map.GetWidth()),
		static_cast<float>(map.GetHeight())
	);

	QTESystem qte;
	qte.Initialize();

	Title title;
	title.Initialize();

	int currentSceen = TITLE;

	bool wasTouchigBarrier = false;

	//ゲームループ中かどうかのフラグ
	bool isRunning = true;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0 && isRunning) {
		// フレームの開始
		Novice::BeginFrame();

		//毎フレーム入力を受け取る
		input.Update();
		input.DrawDebug();

		//フルスクリーン
		if (input.IsKeyTrigger(DIK_F11) ||
			input.IsButtonTrigger(XINPUT_GAMEPAD_START))
		{
			isFullScreen = !isFullScreen;

			if (isFullScreen)
			{
				Novice::SetWindowMode(kFullscreen);
			}
			else
			{
				Novice::SetWindowMode(kWindowed);
			}
		}

		if ((input.IsKeyTrigger(DIK_ESCAPE) || input.IsButtonTrigger(XINPUT_GAMEPAD_BACK)) &&
			(currentSceen == PLAY || currentSceen == BOSS || currentSceen == PINK || currentSceen == GREEN_BOSS)) {
			currentSceen = MENU;
		}


		switch (currentSceen)
		{
		case TITLE:
		{
			//SPACEかAボタンを押したら
			title.Update(input);
		/*	if (title.isTutorial())
			{
				
			}
			else*/ if (title.isStart())
			{
				player.Initialize();
				camera.Initialize(
					static_cast<float>(map.GetWidth()),
					static_cast<float>(map.GetHeight())
				);

				currentSceen = PLAY;
			}
			else if (title.isExit())
			{
				isRunning = false;
			}

			title.Draw();
			break;

		}
		case PLAY:
		{
			//デバック用
			if (input.IsButtonTrigger(XINPUT_GAMEPAD_RIGHT_THUMB) ||
				input.IsKeyTrigger(DIK_1))
			{
				currentSceen = BOSS;
			}

			Novice::ScreenPrintf(10, 10, "play");
			player.Update(input, map);
			Vector2 PlayerPosition = player.GetPosition();

			int playerTileX = static_cast<int>(PlayerPosition.x) / kTileSize;
			int playerTileY = static_cast<int>(PlayerPosition.y) / kTileSize;

			Novice::ScreenPrintf(
				10, 50,
				"Tile X:%d Y:%d",
				playerTileX, playerTileY
			);


			if (playerTileX >= kMapWidth - 4 &&
				playerTileY <= 4) {
				camera.Initialize(
					static_cast<float>(kBossMapWidth * kTileSize),
					static_cast<float>(kBossMapHeight * kTileSize)
				);

				// ボスマップの中央下へ配置
				player.SetPosition({
					kBossMapWidth * kTileSize / 2.0f,
					kBossMapHeight * kTileSize - 100.0f
					});
				pink = Pink{};
				wasTouchigBarrier = false;
				currentSceen = PINK;
				break;

			}
			if (playerTileX >= kMapWidth - 4 &&
				playerTileY <= kMapHeight-4) {
				camera.Initialize(
					static_cast<float>(kBossMapWidth * kTileSize),
					static_cast<float>(kBossMapHeight * kTileSize)
				);

				// ボスマップの中央下へ配置
				player.SetPosition({
					kBossMapWidth * kTileSize / 2.0f,
					kBossMapHeight * kTileSize - 100.0f
					});
				blue_boss = Blue_Boss{};
				wasTouchigBarrier = false;
				currentSceen = BLUE_BOSS;
				break;

			}

			if (playerTileX <=  4 &&
				playerTileY >= kMapHeight-4) {
				camera.Initialize(
					static_cast<float>(kBossMapWidth * kTileSize),
					static_cast<float>(kBossMapHeight * kTileSize)
				);

				// ボスマップの中央下へ配置
				player.SetPosition({
					kBossMapWidth * kTileSize / 2.0f,
					kBossMapHeight * kTileSize - 100.0f
					});
				green = Green{};
				wasTouchigBarrier = false;
				currentSceen = GREEN_BOSS;
				break;

			}

			camera.Update(player.GetPosition());


			player.Debug();
			map.Debug(camera);
			player.Draw(camera);

			break;
		}

		case BOSS:
		{
			Novice::ScreenPrintf(10, 10, "boss");

			qte.Debug();

			Vector2 PlayerPosition = player.GetPosition();
			int playerTileX = static_cast<int>(PlayerPosition.x) / kTileSize;
			int playerTileY = static_cast<int>(PlayerPosition.y) / kTileSize;

			if (playerTileX >= kMapWidth - 4 &&
				playerTileY <= 3) {
				player.SetPosition({ 640.0f,620.0f });
				currentSceen = BOSS;
				break;
			}
			bool qteStarted = false;

			// QTE開始
			if (!qte.IsPlaying())
			{
				if (input.IsKeyTrigger(DIK_1) ||
					input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_LEFT))
				{
					qte.Start(QTE_BEGINNER);
					qteStarted = true;
				}
				else if (input.IsKeyTrigger(DIK_2) ||
					input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_RIGHT))
				{
					qte.Start(QTE_ADVANCED);
					qteStarted = true;
				}
			}

			// QTE更新
			if (qte.IsPlaying() && !qteStarted)
			{
				qte.Update(input);
			}

			// プレイヤー更新
			if (!qte.IsPlaying())
			{
				player.Update(input, map);
			}
			else if (qte.GetMode() == QTE_BEGINNER)
			{
				player.UpdateMove(input, map);
			}

			// ボス専用フィールドから出ないようにする
			player.ClampToArea(
				static_cast<float>(kBossMapWidth * kTileSize),
				static_cast<float>(kBossMapHeight * kTileSize)
			);

			// カメラ更新
			camera.Update(player.GetPosition());

			// ボス更新
			boss.Update();

			// 描画
			map.DebugBoss(camera);
			boss.Draw(camera);
			player.Draw(camera);

			// 操作説明
			Novice::ScreenPrintf(
				10, 200,
				"DPAD LEFT : BEGINNER"
			);

			Novice::ScreenPrintf(
				10, 220,
				"DPAD RIGHT : ADVANCED"
			);

			// QTEは一番手前に描画
			qte.Draw();

			break;
		}

		case BLUE_BOSS:
		{
			Novice::ScreenPrintf(10, 10, "blue boss");

			// 拘束されていない場合のみプレイヤーを更新
			if (!blue_boss.IsPlayerCaptured())
			{
				player.Update(input, map);
			}

			// ボスマップの外に出ないようにする
			player.ClampToArea(
				static_cast<float>(kBossMapWidth * kTileSize),
				static_cast<float>(kBossMapHeight * kTileSize)
			);

			// 青ボスの更新
			blue_boss.Update(player.GetPosition());

			// 拘束中は水の檻の中心に固定する
			if (blue_boss.IsPlayerCaptured())
			{
				player.SetPosition(
					blue_boss.GetCagePosition()
				);
			}

			// カメラ更新
			camera.Update(player.GetPosition());

			// 描画処理
			map.DebugBoss(camera);
			blue_boss.Draw(camera);
			player.Draw(camera);

			// QTEは最後に描画
			qte.Draw();

			// デバッグ表示
			if (blue_boss.IsPlayerCaptured())
			{
				Novice::ScreenPrintf(
					10, 150, "CAPTURED"
				);
			}

			Novice::ScreenPrintf(
				10, 200,
				"DPAD LEFT : BEGINNER"
			);

			Novice::ScreenPrintf(
				10, 220,
				"DPAD RIGHT : ADVANCED"
			);

			break;
		}
		case PINK:
		{
			//更新処理

			if (qte.IsPlaying())
			{
				qte.Update(input);

				// QTEが終了したか確認
				if (qte.IsSuccess() || qte.IsFailed())
				{
					//int damage = qte.GetDamage();

					// ボスにダメージを与える

					// QTEをリセットする
					qte.Reset();

				}
			}
			else
			{
				player.Update(input, map);
				pink.Update(player.GetPosition());


				bool wasBarrierActive = pink.IsBarrierActive();

				//A攻撃の当たり判定
				if (player.IsAttackActive() && !player.HasAttackHit())
				{
					Vector2 attackPosition = player.GetAttackPosition();
					Vector2 attackSize = player.GetAttackSize();

					Vector2 attackHalfSize = {
						attackSize.x / 2.0f,
						attackSize.y / 2.0f
					};

					if (pink.IsBarrierHit(attackPosition, attackHalfSize))
					{
						pink.DamageBarrier(1);
						player.SetAttackHit();
					}
				}

				//B攻撃の当たり判定

				for (int i = 0; i < player.GetMaxBullets(); i++)
				{
					if (player.IsBulletActive(i))
					{
						Vector2 bulletPosition = player.GetBulletPosition(i);
						float bulletRadius = player.GetBulletRadius(i);

						// バリアとの当たり判定
						if (pink.IsBarrierHit(bulletPosition, { bulletRadius,bulletRadius }))
						{
							pink.DamageBarrier(1);
							player.DeactivateBullet(i);
						}
					}
				}

				if (wasBarrierActive && !pink.IsBarrierActive())
				{
					qte.Start(QTE_BEGINNER);
				}
			}

			player.ClampToArea(

				static_cast<float>(kBossMapWidth * kTileSize),
				static_cast<float>(kBossMapHeight * kTileSize)
			);

			camera.Update(player.GetPosition());

			//描画処理
			map.DebugBoss(camera);
			pink.Draw(camera);
			player.Draw(camera);
			qte.Draw();

			Novice::ScreenPrintf(10, 10, "PINK");

			if (pink.IsBeamHit(
				player.GetPosition(),
				24.0f)) {
				Novice::ScreenPrintf(
					500, 100, "Beam HIT"
				);
			}
			if (pink.IsMagmaHit(player.GetPosition(), { 24.0f,24.0f })) {
				Novice::ScreenPrintf(
					500, 100, "Magma Hit"
				);
			}

			if (pink.IsFlameHit(player.GetPosition(), { 24.0f,24.0f })) {
				Novice::ScreenPrintf(
					500, 100, "Flame Hit"
				);
			}


			break;
		}
		case GREEN_BOSS:
		{
			Novice::ScreenPrintf(10, 10, "Green_Boss");
			player.Update(input, map);
			player.ClampToArea(

				static_cast<float>(kBossMapWidth* kTileSize),
				static_cast<float>(kBossMapHeight* kTileSize)
			);
			camera.Update(player.GetPosition());
			green.Update(player.GetPosition());

			Vector2 PlayerPosition = player.GetPosition();
			int playerTileX = static_cast<int>(PlayerPosition.x) / kTileSize;
			int playerTileY = static_cast<int>(PlayerPosition.y) / kTileSize;

			if (playerTileX >= kMapWidth - 4 &&
				playerTileY <= 3) {
				player.SetPosition({ 640.0f,620.0f });
				currentSceen = GREEN_BOSS;
				break;

			}

			map.DebugBoss(camera);
			green.Draw(camera);
			player.Draw(camera);

			break;
		}
		case MENU:
		{
			Novice::ScreenPrintf(540, 300, "MENU");
			Novice::ScreenPrintf(500, 350, "> Return to Title");
			Novice::ScreenPrintf(480, 390, "SPACE or A : Select");

			if (input.IsKeyTrigger(DIK_SPACE) ||
				input.IsButtonTrigger(XINPUT_GAMEPAD_A)) {
				title.Initialize();
				currentSceen = TITLE;
			}
			break;
		}
		}

		// フレームの終了
		Novice::EndFrame();


	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
