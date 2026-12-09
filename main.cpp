#include <Novice.h>
#include <Xinput.h>
#include <cstdlib>
#include <ctime>

#include "InputManager.h"
#include "Player.h"
#include "Boss.h"
#include "GameConfig.h"
#include "GameSprites.h"
#include "Map.h"
#include "Camera.h"
#include "Pink.h"
#include "BLUE_BOSS.h"
#include "Green_BOSS.h"
#include "QTESystem.h"
#include "Title.h"
#include "Tutorial.h"
#include "SoundManager.h"
#include "GameTimer.h"

#pragma comment(lib, "Xinput.lib")

enum Scene
{
	TITLE,
	PLAY,
	BOSS,
	BOSS_DEFEATED,
	MENU,
	GAME_CLEAR,
	GAME_OVER
};


enum class BossType {
	Test,
	Tutorial,
	Pink,
	Green,
	Blue
};

const char kWindowTitle[] = "1245_バブルタコ";

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);
	GameSprites::Load();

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

	Tutorial tutorial;

	Title title;
	title.LoadResources();
	title.Initialize();

	QTEMode selectedMode = QTE_BEGINNER;

	int currentSceen = TITLE;
	int previousScene = TITLE;

	// サウンド管理
	SoundManager sound;
	sound.Initialize();

	// タイトルBGMを再生
	sound.PlayBGM(BGM_TITLE);

	// BGM切り替え用のシーン保存
	int previousBGMScene = TITLE;


	BossType currentBoss = BossType::Test;

	//ゲームループ中かどうかのフラグ
	bool isRunning = true;

	bool isPinkDefeated = false;
	bool isGreenDefeated = false;
	bool isBlueDefeated = false;
	bool retrySelected = true;


	const auto startBossBattle = [&](BossType bossType)
		{
			switch (bossType) {
			case BossType::Pink:
				pink = Pink{};
				break;
			case BossType::Blue:
				blue_boss = Blue_Boss{};
				break;
			case BossType::Green:
				green = Green{};
				break;
			case BossType::Test:
				boss = Boss{};
				break;
			case BossType::Tutorial:
				return;
			}

			// プレイヤーの初期化（追加）
			player.Initialize();

			const float bossWidth = static_cast<float>(Map::GetBossWidth());
			const float bossHeight = static_cast<float>(Map::GetBossHeight());

			player.SetPosition({ bossWidth * 0.5f, bossHeight - 100.0f });
			camera.Initialize(bossWidth, bossHeight);
			currentBoss = bossType;
			currentSceen = BOSS;
		};

	const auto returnToPlay = [&]() {
		qte.Reset();
		const float mapWidth = static_cast<float>(Map::GetWidth());
		const float mapHeight = static_cast<float>(Map::GetHeight());
		player.SetPosition({ mapWidth * 0.5f, mapHeight * 0.5f });
		camera.Initialize(mapWidth, mapHeight);
		currentSceen = PLAY;
		};

	// ボス撃破演出の開始
	const auto startBossDefeated = [&]()
		{
			// QTEのリセット
			qte.Reset();

			// 撃破演出シーンへ遷移
			currentSceen = BOSS_DEFEATED;
		};


	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0 && isRunning) {
		// フレームの開始
		Novice::BeginFrame();

		//毎フレーム入力を受け取る
		input.Update();
		if (currentSceen != GAME_OVER) {
			input.DrawDebug();
		}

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



		if (input.IsKeyTrigger(DIK_ESCAPE) ||
		input.IsButtonTrigger(XINPUT_GAMEPAD_BACK))
		{
			if (currentSceen == PLAY || currentSceen == BOSS)
			{
				sound.PlaySE(SE_MENU_OPEN);

				previousScene = currentSceen;
				currentSceen = MENU;
			}
			else if (currentSceen == MENU)
			{
				sound.PlaySE(SE_CANCEL);

				currentSceen = previousScene;
			}
		}


		switch (currentSceen)
		{
		case TITLE:
		{
			//SPACEかAボタンを押したら
			title.Update(input, sound);
			if (title.isTutorial())
			{
				tutorial.Initialize(player, qte);
				currentBoss = BossType::Tutorial;
				currentSceen = BOSS;
				break;
			}
			else if (title.isStart())
			{
				selectedMode = title.GetMode();
				isPinkDefeated = false;
				isBlueDefeated = false;
				isGreenDefeated = false;
				player.Initialize();
				qte.Reset();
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
				currentBoss = BossType::Test;
				currentSceen = BOSS;
				break;
			}

			Novice::ScreenPrintf(10, 10, "play");
			player.Update(input, map, sound);
			Vector2 PlayerPosition = player.GetPosition();

			int playerTileX = static_cast<int>(PlayerPosition.x) / kTileSize;
			int playerTileY = static_cast<int>(PlayerPosition.y) / kTileSize;

			Novice::ScreenPrintf(
				10, 50,
				"Tile X:%d Y:%d",
				playerTileX, playerTileY
			);


			if (!isPinkDefeated && map.IsAtPinkEntrance(PlayerPosition)) {
				startBossBattle(BossType::Pink);
				break;
			}
			if (!isBlueDefeated && map.IsAtBlueEntrance(PlayerPosition)) {
				startBossBattle(BossType::Blue);
				break;
			}

			if (!isGreenDefeated && map.IsAtGreenEntrance(PlayerPosition)) {
				startBossBattle(BossType::Green);
				break;
			}
			camera.Update(player.GetPosition());

			player.Debug();
			map.DrawPlay(camera, isPinkDefeated, isBlueDefeated, isGreenDefeated);
			player.Draw(camera);

			break;
		}

		case BOSS:
		{
			switch (currentBoss) {
			case BossType::Test:
			{
				Novice::ScreenPrintf(10, 10, "boss");

				qte.Debug();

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
					qte.Update(input, sound);
				}

				// プレイヤー更新
				if (!qte.IsPlaying())
				{
					player.Update(input, map, sound);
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
			case BossType::Pink:
			{
#pragma region PinkBoss
				// QTE中
				if (qte.IsPlaying())
				{
					qte.Update(input, sound);

					if (qte.IsSuccess() || qte.IsFailed())
					{
						if (qte.GetDamage() > 0)
						{
							pink.TakeDamage(qte.GetDamage());

							sound.PlaySE(SE_CRITICAL_HIT);
						}

						qte.Reset();
					}
				}
				// 通常戦闘中
				else
				{
					// プレイヤー更新
					player.Update(input, map, sound);

					// ボスの更新
					pink.Update(player.GetPosition());

					// ボス本体との衝突
					player.ResolveCircleCollision(
						pink.GetPosition(),
						pink.GetRadius()
					);

					// バリアオブジェクトとの衝突
					pink.ResolveBarrierCollision(player);

					// 移動範囲の制限
					player.ClampToArea(
						static_cast<float>(Map::GetBossWidth()),
						static_cast<float>(Map::GetBossHeight())
					);

					// 攻撃位置も更新する
					if (player.IsAttackActive())
					{
						player.UpdateAttackPosition();
					}

					// 押し戻し後の座標を取得
					const Vector2 playerPosition = player.GetPosition();

					//==============================
					// ボスからプレイヤーへの攻撃判定
					//==============================

					const Vector2 playerSize = player.GetSize();

					const Vector2 playerHalfSize = {
						playerSize.x / 2.0f,
						playerSize.y / 2.0f
					};

					// 共通弾
					if (pink.CheckBulletHit(
						playerPosition,
						playerSize))
					{
						player.TakeDamage(1, sound);
					}

					// マグマ
					if (pink.IsMagmaHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					// 火炎放射
					if (pink.IsFlameHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					// ビーム
					if (pink.IsBeamHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					// 物体投げ
					if (pink.IsThrowObjectHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					// 打撃攻撃
					if (pink.IsStrikeHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					// 攻撃前のバリア状態を保存
					const bool wasBarrierActive =
						pink.IsBarrierActive();
					//==============================
					// プレイヤーからボスへの
					// 攻撃判定
					//==============================


					// A攻撃
					if (player.IsAttackActive() &&
						!player.HasAttackHit())
					{
						const Vector2 size =
							player.GetAttackSize();

						const Vector2 halfSize = {
							size.x / 2.0f,
							size.y / 2.0f
						};

						// バリアオブジェクトへの攻撃
						if (pink.TryBreakBarrierObject(
							player.GetAttackPosition(),
							halfSize,
							sound))
						{
							player.SetAttackHit();
						}
						// ボス本体への攻撃（追加）
						else if (!pink.IsBarrierActive() &&
								pink.IsMeleeHit(
									player.GetAttackPosition(),
									halfSize))
						{
							pink.TakeDamage(player.GetAttackDamage());

							sound.PlaySE(SE_BOSS_DAMAGE);

							player.SetAttackHit();
						}
					}

					// B攻撃
					for (int i = 0; i < player.GetMaxBullets(); i++)
					{
						// 使用していない弾は無視
						if (!player.IsBulletActive(i))
						{
							continue;
						}

						const Vector2 bulletPosition =
							player.GetBulletPosition(i);

						const float radius =
							player.GetBulletRadius(i);

						// バリア発生中
						if (pink.IsBarrierActive())
						{
							if (pink.TryBreakBarrierObject(
								bulletPosition,
								{ radius, radius },
								sound))
							{
								player.DeactivateBullet(i);
							}
							else if (pink.IsBulletHit(
								bulletPosition, radius))
							{
								// バリア中は本体にダメージを与えない
								player.DeactivateBullet(i);
							}
						}
						// バリアが発生していない場合
						else
						{
							if (pink.IsBulletHit(
								bulletPosition,
								radius))
							{
								pink.TakeDamage(
									player.GetBulletDamage(i)
								);

								sound.PlaySE(SE_BOSS_DAMAGE);

								player.DeactivateBullet(i);
							}
						}
					}

					// バリアが破壊されたらQTE開始
					if (wasBarrierActive &&
						!pink.IsBarrierActive())
					{
						qte.Start(selectedMode);
					}
				}

				// カメラ更新
				camera.Update(player.GetPosition());

				// 描画処理
				map.DrawPinkBoss(camera);
				pink.Draw(camera);
				player.Draw(camera);
				pink.DrawHpGauge();
				qte.Draw();


				// デバッグ表示
				Novice::ScreenPrintf(10, 10, "PINK");
				Novice::ScreenPrintf(
					10, 120, "HP : %d", player.GetHp()
				);

				if (player.GetHp() <= 0)
				{
					retrySelected = true;
					currentSceen = GAME_OVER;
				}
				else if (pink.IsDead())
				{
					isPinkDefeated = true;
					startBossDefeated();
				}



				break;
#pragma endregion
			}

			case BossType::Green:
			{
				// プレイヤー更新
				if (qte.IsPlaying())
				{
					qte.Update(input, sound);
					if (qte.IsSuccess() || qte.IsFailed())
					{
						if (qte.GetDamage() > 0)
						{
							green.TakeDamage(qte.GetDamage());

							sound.PlaySE(SE_CRITICAL_HIT);
						}

						qte.Reset();
					}

				}
				else
				{
					player.Update(input, map, sound);
					// 移動範囲の制限
					player.ClampToArea(
						static_cast<float>(Map::GetBossWidth()),
						static_cast<float>(Map::GetBossHeight())
					);

					const Vector2 playerPosition = player.GetPosition();
					const Vector2 playerSize = player.GetSize();
					const Vector2 playerHalfSize = {
						playerSize.x / 2.0f,
						playerSize.y / 2.0f
					};

					// ボス更新
					green.Update(player.GetPosition());

					// ダッシュ中以外は押し出す
					if (!green.IsDashing())
					{
						player.ResolveCircleCollision(
							green.GetPosition(),
							green.GetRadius()
						);
					}

					// 押し戻し後の移動範囲制限
					player.ClampToArea(
						static_cast<float>(Map::GetBossWidth()),
						static_cast<float>(Map::GetBossHeight())
					);

					// 攻撃位置の再計算
					if (player.IsAttackActive())
					{
						player.UpdateAttackPosition();
					}

					// 攻撃前のブレイク状態を保存
					const bool wasStunned = green.IsStunned();

					//==============================
					// プレイヤーのA攻撃
					//==============================
					if (player.IsAttackActive() &&
						!player.HasAttackHit())
					{
						const Vector2 size = player.GetAttackSize();

						const Vector2 halfSize = {
							size.x / 2.0f,
							size.y / 2.0f
						};

						// 植物への攻撃
						if (green.TryBreakPlant(
							player.GetAttackPosition(),
							halfSize, sound))
						{
							player.SetAttackHit();
						}
						// ボス本体への攻撃
						else if (!green.IsPlantActive() &&
								green.TryHitBody(
									player.GetAttackPosition(),
									halfSize,
									player.GetAttackDamage()))
						{
							sound.PlaySE(SE_BOSS_DAMAGE);

							player.SetAttackHit();
						}
					}
					// プレイヤーのB攻撃
					for (int i = 0; i < player.GetMaxBullets(); i++)
					{
						if (!player.IsBulletActive(i))
						{
							continue;
						}

						const Vector2 bulletPosition =
							player.GetBulletPosition(i);

						const float radius =
							player.GetBulletRadius(i);

						// 植物への攻撃
						if (green.TryBreakPlant(
							bulletPosition,
							{ radius, radius }, sound))
						{
							player.DeactivateBullet(i);
						}
						// ボス本体への攻撃
						else if (green.IsBulletHit(
							bulletPosition, radius))
						{
							if (!green.IsPlantActive())
							{
								green.TakeDamage(
									player.GetBulletDamage(i)
								);

								sound.PlaySE(SE_BOSS_DAMAGE);
							}

							player.DeactivateBullet(i);
						}
					}



					const bool greenHit =
						green.IsAttackHit(playerPosition, playerHalfSize);

					if (greenHit) {
						player.TakeDamage(1, sound);
					}
					// 共通弾の被弾判定
					if (green.CheckBulletHit(player.GetPosition(), playerSize))
					{
						player.TakeDamage(1, sound);
					}

					// ダッシュギミックの成功判定
					const bool isDashSuccess =
						green.FinishDashGimmick(greenHit);

					// 植物ギミックの成功判定
					const bool isPlantSuccess =
						!wasStunned && green.IsStunned();

					// QTE開始
					if (!green.IsDefeated() &&
						player.GetHp() > 0 &&
						(isDashSuccess || isPlantSuccess))
					{
						sound.PlaySE(SE_BREAK);

						qte.Start(selectedMode);
					}
				}


				// カメラ更新
				camera.Update(player.GetPosition());

				// 描画処理
				// 描画処理
				map.DebugBoss(camera);
				green.Draw(camera);
				player.Draw(camera);
				green.DrawHpGauge(); // 追加
				qte.Draw();

				if (player.GetHp() <= 0)
				{
					qte.Reset();
					retrySelected = true;
					currentSceen = GAME_OVER;
				}
				else if (green.IsDefeated())
				{
					isGreenDefeated = true;
					startBossDefeated();
				}

				break;
#pragma endregion
			}

			case BossType::Blue:
			{
#pragma region BlueBoss
				//==============================
				// QTE中
				//==============================
				if (qte.IsPlaying())
				{
					qte.Update(input, sound);

					if (qte.IsSuccess() || qte.IsFailed())
					{
						if (qte.GetDamage() > 0)
						{
							blue_boss.TakeDamage(qte.GetDamage());

							sound.PlaySE(SE_CRITICAL_HIT);
						}

						qte.Reset();
					}
				}
				//==============================
				// 通常戦闘中
				//==============================
				else
				{
					// プレイヤー更新
					player.Update(
						input,
						map,
						sound,
						!blue_boss.IsPlayerCaptured()
					);

					// 移動範囲の制限
					player.ClampToArea(
						static_cast<float>(kBossMapWidth * kTileSize),
						static_cast<float>(kBossMapHeight * kTileSize)
					);

					// 青ボスの更新
					blue_boss.Update(player.GetPosition());

					if (!blue_boss.IsPlayerCaptured())
					{
						player.ResolveCircleCollision(
							blue_boss.GetPosition(),
							blue_boss.GetRadius()
						);
					}
					// 拘束中は水の檻の中心に固定
					if (blue_boss.IsPlayerCaptured())
					{
						player.SetPosition(
							blue_boss.GetCagePosition()
						);
					}

					// プレイヤーの情報を取得
					const Vector2 playerPosition =
						player.GetPosition();

					const Vector2 playerSize =
						player.GetSize();

					const Vector2 playerHalfSize = {
						playerSize.x / 2.0f,
						playerSize.y / 2.0f
					};

					// 迎撃前のブレイク状態を保存
					const bool wasStunned =
						blue_boss.IsStunned();

					//==============================
					// 水の檻の迎撃判定
					//==============================
					if (blue_boss.IsPlayerCaptured())
					{
						if (player.IsAttackActive() &&
							!player.HasAttackHit())
						{
							const Vector2 size =
								player.GetAttackSize();

							const Vector2 halfSize = {
								size.x / 2.0f,
								size.y / 2.0f
							};

							if (blue_boss.TryInterceptCageBullet(
								player.GetAttackPosition(),
								halfSize))
							{
								player.SetAttackHit();
							}
						}
					}

					//==============================
					// 水の檻の被弾判定
					//==============================
					if (blue_boss.CheckCageBulletHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					//==============================
					// 共通弾の被弾判定
					//==============================
					if (blue_boss.CheckBulletHit(
						playerPosition,
						playerSize))
					{
						player.TakeDamage(1, sound);
					}

					// 竜巻の被弾判定
					if (blue_boss.IsWaterTornadoHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(1, sound);
					}

					// バブルの爆発による被弾
					if (blue_boss.IsBubbleExplosionHit(
						playerPosition,
						playerHalfSize))
					{
						player.TakeDamage(2, sound);
					}

					// 拘束されていない場合のA攻撃
					if (!blue_boss.IsPlayerCaptured())
					{
						if (player.IsAttackActive() &&
							!player.HasAttackHit())
						{
							const Vector2 size = player.GetAttackSize();

							const Vector2 halfSize = {
								size.x / 2.0f,
								size.y / 2.0f
							};

							// バブルへの攻撃
							if (blue_boss.TryBreakBubble(
								player.GetAttackPosition(),
								halfSize))
							{
								player.SetAttackHit();
							}
							// ボス本体への攻撃
							else if (blue_boss.IsMeleeHit(
								player.GetAttackPosition(),
								halfSize))
							{
								blue_boss.TakeDamage(
									player.GetAttackDamage()
								);

								sound.PlaySE(SE_BOSS_DAMAGE);

								player.SetAttackHit();
							}
						}
					}

					// B攻撃の当たり判定
					if (!blue_boss.IsPlayerCaptured())
					{
						for (int i = 0; i < player.GetMaxBullets(); i++)
						{
							// 使用していない弾は無視
							if (!player.IsBulletActive(i))
							{
								continue;
							}

							const Vector2 bulletPosition =
								player.GetBulletPosition(i);

							const float radius =
								player.GetBulletRadius(i);

							// 弾とボス本体の当たり判定
							// バブルへの攻撃
							if (blue_boss.TryBreakBubble(
								bulletPosition,
								{ radius, radius }))
							{
								player.DeactivateBullet(i);
							}
							// ボス本体への攻撃
							else if (blue_boss.IsBulletHit(
								bulletPosition,
								radius))
							{
								blue_boss.TakeDamage(
									player.GetBulletDamage(i)
								);

								sound.PlaySE(SE_BOSS_DAMAGE);

								player.DeactivateBullet(i);
							}
						}
					}

					//==============================
					// ブレイクした瞬間にQTE開始
					//==============================
					if (!wasStunned &&
						blue_boss.IsStunned() &&
						!blue_boss.IsDead() &&
						player.GetHp() > 0)
					{
						sound.PlaySE(SE_BREAK);

						qte.Start(selectedMode);
					}
				}
				//==============================
				// カメラ更新
				//==============================
				camera.Update(player.GetPosition());

				//==============================
				// 描画処理
				//==============================
				map.DebugBoss(camera);
				blue_boss.Draw(camera);
				player.Draw(camera);

				// ボスのHPゲージ
				blue_boss.DrawHpGauge();

				// QTEは一番手前に描画
				qte.Draw();

				//==============================
				// ゲームオーバー判定
				//==============================
				if (player.GetHp() <= 0)
				{
					qte.Reset();
					currentSceen = GAME_OVER;
				}
				else if (blue_boss.IsDead())
				{
					isBlueDefeated = true;
					startBossDefeated();
				}

				break;
#pragma endregion
			}

			case BossType::Tutorial:
			{
				if (tutorial.Update(input, map, player, qte, sound)) {
					qte.Reset();
					title.Initialize();
					currentSceen = TITLE;
					break;
				}

				title.DrawTutorialBackground();
				tutorial.Draw(player, qte);
				break;
			}
			}

			break;
		}
		case BOSS_DEFEATED:
		{

			// 撃破したボスに応じてマップを描画
			switch (currentBoss)
			{
			case BossType::Pink:
				map.DrawPinkBoss(camera);
				break;

			case BossType::Blue:
				map.DebugBoss(camera);
				break;

			case BossType::Green:
				map.DebugBoss(camera);
				break;

			default:
				break;
			}

			// プレイヤーの描画
			player.Draw(camera);

			// 撃破メッセージ
			Novice::ScreenPrintf(
				550, 300,
				"BOSS DEFEATED!!"
			);

			// 撃破演出の終了
			if (!sound.IsBGMPlaying())
			{
				// 全ボス撃破判定
				if (isPinkDefeated &&
					isGreenDefeated &&
					isBlueDefeated)
				{
					currentSceen = GAME_CLEAR;
				}
				else
				{
					returnToPlay();
				}
			}

			break;
		}




		case MENU:
		{
			Novice::ScreenPrintf(540, 300, "MENU");
			Novice::ScreenPrintf(500, 350, "> Return to Title");
			Novice::ScreenPrintf(480, 390, "SPACE or A : Select");
			Novice::ScreenPrintf(480, 420, "ESC or BACK : Resume");

			if (input.IsKeyTrigger(DIK_SPACE) ||
				input.IsButtonTrigger(XINPUT_GAMEPAD_A))
			{
				sound.PlaySE(SE_DECISION);

				title.Initialize();
				currentSceen = TITLE;
			}

			break;
		}

		case GAME_CLEAR:
		{
			if (input.IsKeyTrigger(DIK_SPACE) ||
				input.IsButtonTrigger(XINPUT_GAMEPAD_A))
			{
				sound.PlaySE(SE_DECISION);

				title.Initialize();
				currentSceen = TITLE;
			}
			break;
		}

		case GAME_OVER:
		{
			if (input.IsKeyTrigger(DIK_UP) ||
				input.IsKeyTrigger(DIK_W) ||
				input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_UP))
			{
				if (!retrySelected)
				{
					retrySelected = true;
					sound.PlaySE(SE_SELECT);
				}
			}
			else if (input.IsKeyTrigger(DIK_DOWN) ||
					 input.IsKeyTrigger(DIK_S) ||
					 input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_DOWN))
			{
				if (retrySelected)
				{
					retrySelected = false;
					sound.PlaySE(SE_SELECT);
				}
			}

			const GameSprites::Sprite& background = retrySelected
				? GameSprites::gameOverRetry : GameSprites::gameOverTitle;
			const Vector2 size = {
				static_cast<float>(kWindowWidth), static_cast<float>(kWindowHeight)
			};
			background.Draw({ size.x * 0.5f, size.y * 0.5f }, size);

			if (input.IsKeyTrigger(DIK_SPACE) ||
				input.IsButtonTrigger(XINPUT_GAMEPAD_A))
			{
				sound.PlaySE(SE_DECISION);

				if (retrySelected)
				{
					player.Initialize();
					qte.Reset();
					startBossBattle(currentBoss);
				}
				else
				{
					title.Initialize();
					currentSceen = TITLE;
				}
			}

			break;
		}
		}

		//==============================
		// BGMの切り替え
		//==============================
		if (currentSceen != previousBGMScene)
		{
			switch (currentSceen)
			{
			case TITLE:
				sound.PlayBGM(BGM_TITLE);
				break;

			case PLAY:
				// メニューから戻った場合は再生し直さない
				if (previousBGMScene != MENU)
				{
					sound.PlayBGM(BGM_PLAY);
				}
				break;

			case BOSS:
				// メニューから戻った場合は再生し直さない
				if (previousBGMScene != MENU)
				{
					switch (currentBoss)
					{
					case BossType::Pink:
						sound.PlayBGM(BGM_PINK_BOSS);
						break;

					case BossType::Blue:
						sound.PlayBGM(BGM_BLUE_BOSS);
						break;

					case BossType::Green:
						sound.PlayBGM(BGM_GREEN_BOSS);
						break;

					case BossType::Test:
						sound.PlayBGM(BGM_PINK_BOSS);
						break;

					case BossType::Tutorial:
						sound.PlayBGM(BGM_PLAY);
						break;
					}
				}
				break;

			case BOSS_DEFEATED:
				sound.PlayBGM(BGM_BOSS_DEFEATED);
				break;

			case MENU:
				// 現在のBGMをそのまま流す
				break;

			case GAME_CLEAR:
				sound.PlayBGM(BGM_CLEAR);
				break;

			case GAME_OVER:
				sound.PlayBGM(BGM_GAME_OVER);
				break;
			}

			// 現在のシーンを保存
			previousBGMScene = currentSceen;
		}

		// フレームの終了
		Novice::EndFrame();

	}

	// BGMの停止
	sound.StopBGM();

	// ライブラリの終了
	Novice::Finalize();
	return 0;

}