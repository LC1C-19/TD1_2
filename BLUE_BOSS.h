#pragma once
#include "Vector2.h"
#include "Camera.h"

class Blue_Boss
{
	public:
		static const int kMaxBullets = 100;	// 最大弾数

		struct Bullet {
			Vector2 position;
			Vector2 velocity;
			float radius;
			bool isActive;
		};
		
		Blue_Boss();//ボス初期化関数呼び出し
		void Update();
		void Draw(const Camera& camera) const;

	private:

		static const int kMaxGimmick_GreatTechnique_Bubble = 4;	// 敵の大技（バブル）
		struct Gimmick_GreatTechnique_Bubble {
			Vector2 position;
			Vector2 velocity;
			float radius;
			bool isActive;
		};

		// 大技の各状態の時間
		static constexpr int kWaitTime = 60 * 5;		// 待機
		static constexpr int kChargeTime = 60 * 2;		// 予備動作
		static constexpr int kAttackTime = 60 * 100;		// 大技発動
		static constexpr int kCoolDownTime = 60 * 3;	// 攻撃後の硬直

		// 大技の状態シーン
		enum class AttackState 
		{
			WAIT,		// 待機
			CHARGE,		// 予備動作
			ATTACK,		// 大技発動
			COOL_DOWN	// 攻撃後の硬直
		};
		AttackState attackState;

		//=============================================
		int specialAttackTimer;	// 大技全体の進む時間
		//=============================================

		int warpTimer_;		// ワープタイマー
		int attackTimer_;	// 攻撃タイマー

		// 大技の処理
		void UpdateSpecialAttack();
		void Draw_UpdateSpecialAttack(const Camera& camera) const;

		void Warp();
		void FireRadialBullets();

		Vector2 position_;
		float radius_;

		

		Bullet bullets_[kMaxBullets];
		Gimmick_GreatTechnique_Bubble gimmick_greatTechnique_Bubble[kMaxGimmick_GreatTechnique_Bubble];
	};

