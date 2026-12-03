#pragma once
#include "Vector2.h"
#include "Camera.h"



class Blue_Boss
{
	public:
		static const int kMaxBullets = 100;	// 最大弾数
		static const int kMaxGimmick_GreatTechnique_WaterTornado = 4;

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

		// 敵の大技（バブル）
		static const int kMaxGimmick_GreatTechnique_Bubble = 4;	
		struct Gimmick_GreatTechnique_Bubble {
			Vector2 position;
			Vector2 velocity;
			float radius;
			bool isActive;
			int hp;
		};

		// 敵の大技（竜巻）
		struct Gimmick_GreatTechnique_WaterTornado
		{
			Vector2 position;
			float width;
			float height;

			float angle;             // 現在の角度
			float angleSpeed;        // 回転速度
			float orbitRadius;       // 回転半径
			float orbitExpandSpeed;  // 半径の拡大速度
			float alpha;             // 透明度

			bool isActive;
		};

		// 大技の各状態の時間
		static constexpr int kWaitTime = 60 * 5;		// 待機
		static constexpr int kChargeTime = 60 * 2;		// 予備動作
		static constexpr int kAttackTime = 60 * 100;		// 大技発動
		static constexpr int kCoolDownTime = 60 * 3;	// 攻撃後の硬直

		static constexpr int kWaterTornadoAttackTime = 60 * 8;

		int randomIndex;

		// 大技の状態シーン
		enum class AttackState 
		{
			WAIT,		// 待機
			CHARGE,		// 予備動作
			ATTACK,		// 大技発動
			COOL_DOWN	// 攻撃後の硬直
		};
		AttackState attackState;

		enum class AttackType
		{
			BUBBLE,  // バブル攻撃
			WaterTornado    // 新しい大技（仮）
		};
		AttackType attackType;

		//=============================================
		int specialAttackTimer;	// 大技全体の進む時間
		//=============================================

		int warpTimer_;		// ワープタイマー
		int attackTimer_;	// 攻撃タイマー

		// 大技の処理
		void UpdateSpecialAttack();
		void Draw_UpdateSpecialAttack(const Camera& camera) const;
		void Draw_UpdateSpecialAttack_2(const Camera& camera) const;

		void Warp();
		void FireRadialBullets();

		Vector2 position_;
		float radius_;

		

		Bullet bullets_[kMaxBullets];
		Gimmick_GreatTechnique_Bubble gimmick_greatTechnique_Bubble[kMaxGimmick_GreatTechnique_Bubble];
		Gimmick_GreatTechnique_WaterTornado gimmick_greatTechnique_WaterTornado[kMaxGimmick_GreatTechnique_WaterTornado];
	};

