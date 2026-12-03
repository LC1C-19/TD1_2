#include "BLUE_BOSS.h"
#include "Boss.h"
#include "Player.h"
#include "Camera.h"
#include "Map.h"
#include <Novice.h>
#include <cmath>
#include <cstdlib>


//スクリーン
namespace 
{
	const float kPi = 3.14f;
	const int kScreenWidth = 1280;
	const int kScreenHeight = 720;
}



//========================================================
//ボス初期化関数
//========================================================
Blue_Boss::Blue_Boss() 
{
	//ボス最初の位置
	position_ = { 640.0f,150.0f };
	radius_ = 30.0f;

	// 大技の初期化
	attackState = AttackState::WAIT;//最初のシーン
	specialAttackTimer = kWaitTime;

	//warpTimer_ = 180;	// ワープタイマー
	//attackTimer_ = 120;	// 攻撃タイマー

	// ボス通常弾の初期化
	for (int i = 0;i < kMaxBullets;i++) {
		bullets_[i].position = {};
		bullets_[i].velocity = {};
		bullets_[i].radius = 6.0f;
		bullets_[i].isActive = false;
	}

	// 大技の泡の初期化
	for (int i = 0; i < kMaxGimmick_GreatTechnique_Bubble; i++) {
		gimmick_greatTechnique_Bubble[i].position = {};
		gimmick_greatTechnique_Bubble[i].radius = 100.0f;
		gimmick_greatTechnique_Bubble[i].isActive = false;
	}

}


void Blue_Boss::Update() {

	// 大技の更新
	UpdateSpecialAttack();

}


//========================================================
// スペシャル大技攻撃
//========================================================
void Blue_Boss::UpdateSpecialAttack() 
{
	specialAttackTimer--;

	//----------------------------------------------------
	// 大技の状態シーン
	//----------------------------------------------------
	switch (attackState)
	{
		case AttackState::WAIT: //待機

			if (specialAttackTimer <= 0) 
			{
				attackState = AttackState::CHARGE;
				specialAttackTimer = kChargeTime;
			}
			break;

		case AttackState::CHARGE:// 予備動作

			if (specialAttackTimer <= 0) 
			{
				attackState = AttackState::ATTACK;
				specialAttackTimer = kAttackTime;

				// バブルの生成
				// ボスマップの幅と高さ
				float mapWidth = kBossMapWidth * kTileSize;
				float mapHeight = kBossMapHeight * kTileSize;

				// 壁からの距離
				float margin = 150.0f;

				// 左上
				gimmick_greatTechnique_Bubble[0].position = { margin, margin };
				// 右上
				gimmick_greatTechnique_Bubble[1].position = { mapWidth - margin, margin };
				// 左下
				gimmick_greatTechnique_Bubble[2].position = { margin, mapHeight - margin };
				// 右下
				gimmick_greatTechnique_Bubble[3].position = { mapWidth - margin, mapHeight - margin };

				// 全バブルを有効化
				for (int i = 0; i < kMaxGimmick_GreatTechnique_Bubble; i++)
				{
					gimmick_greatTechnique_Bubble[i].isActive = true;
				}
			}
			break;

		case AttackState::ATTACK:// 大技発動
		
			// 大技開始からの経過フレーム
			/*int elapsedTime = kAttackTime - specialAttackTimer_;*/

			 // 今後ここにバブルの移動処理を書く


			if (specialAttackTimer <= 0) {

				// バブルを消す
				for (int i = 0; i < kMaxGimmick_GreatTechnique_Bubble; i++) {
					gimmick_greatTechnique_Bubble[i].isActive = false;
				}

				attackState = AttackState::COOL_DOWN;
				specialAttackTimer = kCoolDownTime;
			}
			break;
		

		case AttackState::COOL_DOWN:// 攻撃後の硬直

			if (specialAttackTimer <= 0) {
				attackState = AttackState::WAIT;
				specialAttackTimer = kWaitTime;
			}
			break;
	}
}

//========================================================
// 【描画】スペシャル大技攻撃
//========================================================
void Blue_Boss::Draw_UpdateSpecialAttack(const Camera& camera)const
{
	for (int i = 0;i < kMaxGimmick_GreatTechnique_Bubble;i++) {


		Vector2 ScreenToClient = camera.WorldToScreen(gimmick_greatTechnique_Bubble[i].position);

		if (gimmick_greatTechnique_Bubble[i].isActive) {
			Novice::DrawEllipse(
				static_cast<int>(ScreenToClient.x),
				static_cast<int>(ScreenToClient.y),
				static_cast<int>(gimmick_greatTechnique_Bubble[i].radius),
				static_cast<int>(gimmick_greatTechnique_Bubble[i].radius),
				0.0f,
				BLUE,
				kFillModeSolid
			);
		}
	}
}

void Blue_Boss::Draw(const Camera& camera) const
{

	// ワールド座標からスクリーン座標へ
	Vector2 screenPosition = camera.WorldToScreen(position_);

	float drawX = screenPosition.x /*- size_.x / 2.0f*/;
	float drawY = screenPosition.y /*- size_.y / 2.0f*/;

	//ボス
	Novice::DrawEllipse(
		static_cast<int>(drawX),
		static_cast<int>(drawY),
		static_cast<int>(radius_),
		static_cast<int>(radius_),
		0.0f,
		BLUE,
		kFillModeSolid
	);

	//弾
	for (int i = 0;i < kMaxBullets;i++) {
		if (bullets_[i].isActive) {
			Novice::DrawEllipse(
				static_cast<int>(bullets_[i].position.x),
				static_cast<int>(bullets_[i].position.y),
				static_cast<int>(bullets_[i].radius),
				static_cast<int>(bullets_[i].radius),
				0.0f,
				WHITE,
				kFillModeSolid
			);
		}
	}

	// 【描画】スペシャル大技攻撃
	Draw_UpdateSpecialAttack(camera);

	Novice::ScreenPrintf(10, 10, "Timer : %d", specialAttackTimer);

	Novice::ScreenPrintf(10, 30, "State : %d",
		static_cast<int>(attackState));

	Novice::ScreenPrintf(10, 50, "Bubble : %d",
		gimmick_greatTechnique_Bubble[0].isActive);
}