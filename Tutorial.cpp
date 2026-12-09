#include "Tutorial.h"
#include "Collision.h"
#include "GameSprites.h"
#include "inputManager.h"
#include "Player.h"
#include "QTESystem.h"

#include <Novice.h>

namespace {
	constexpr Vector2 kPlayerStart{ 545.0f, 560.0f };
	constexpr Vector2 kDummyPosition{ 760.0f, 560.0f };
	constexpr Vector2 kDummySize{ 80.0f, 80.0f };
	constexpr Vector2 kDummyHitRadius{ 30.0f, 30.0f };
	constexpr float kPracticeWidth = static_cast<float>(kWindowWidth);
	constexpr float kPracticeHeight = static_cast<float>(kWindowHeight);
}

void Tutorial::Initialize(Player& player, QTESystem& qte) {
	hasHitPracticeDummy_ = false;
	isComplete_ = false;
	returnToTitleSelected_ = true;
	qte.Reset();
	player.Initialize();
	player.SetPosition(kPlayerStart);
	camera_.Initialize(kPracticeWidth, kPracticeHeight);
}

bool Tutorial::Update(
    const InputManager& input,
    const Map& map,
    Player& player,
    QTESystem& qte,
    SoundManager& sound)
{
    const bool confirmPressed =
        input.IsKeyTrigger(DIK_SPACE) ||
        input.IsButtonTrigger(XINPUT_GAMEPAD_A);

    // チュートリアル終了画面
    if (isComplete_)
    {
        if (input.IsKeyTrigger(DIK_UP) ||
            input.IsKeyTrigger(DIK_W) ||
            input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_UP))
        {
            if (!returnToTitleSelected_)
            {
                returnToTitleSelected_ = true;
                sound.PlaySE(SE_SELECT);
            }
        }
        else if (input.IsKeyTrigger(DIK_DOWN) ||
                 input.IsKeyTrigger(DIK_S) ||
                 input.IsButtonTrigger(XINPUT_GAMEPAD_DPAD_DOWN))
        {
            if (returnToTitleSelected_)
            {
                returnToTitleSelected_ = false;
                sound.PlaySE(SE_SELECT);
            }
        }

        if (!confirmPressed)
        {
            return false;
        }

        // 決定音
        sound.PlaySE(SE_DECISION);

        if (returnToTitleSelected_)
        {
            return true;
        }

        Initialize(player, qte);
        return false;
    }

    // QTE実行中
    if (qte.IsPlaying())
    {
        qte.Update(input,sound);
        return false;
    }

    // QTE結果画面
    if (qte.IsSuccess() || qte.IsFailed())
    {
        if (!confirmPressed)
        {
            return false;
        }

        // 決定音
        sound.PlaySE(SE_DECISION);

        if (qte.GetMode() == QTE_ADVANCED)
        {
            isComplete_ = true;
            return false;
        }

        qte.Start(QTE_ADVANCED);
        return false;
    }

    // プレイヤー更新
    player.Update(input, map, sound);
    player.ClampToArea(kPracticeWidth, kPracticeHeight);

    if (hasHitPracticeDummy_)
    {
        // 攻撃判定の表示が終わってから次の練習へ移る
        if (!player.IsAttackActive())
        {
            qte.Start(QTE_BEGINNER);
        }

        return false;
    }

    if (!player.IsAttackActive() || player.HasAttackHit())
    {
        return false;
    }

    const Vector2 attackSize = player.GetAttackSize();

    const Vector2 attackHalfSize = {
        attackSize.x * 0.5f,
        attackSize.y * 0.5f
    };

    // 練習用の敵との当たり判定
    if (collision::IntersectsBoxEllipse(
        player.GetAttackPosition(),
        attackHalfSize,
        kDummyPosition,
        kDummyHitRadius))
    {
        player.SetAttackHit();
        hasHitPracticeDummy_ = true;

        // 攻撃が当たった音
        sound.PlaySE(SE_BOSS_DAMAGE);
    }

    return false;
}

void Tutorial::Draw(const Player& player, const QTESystem& qte) const {
	GameSprites::practiceDummy.Draw(camera_.WorldToScreen(kDummyPosition), kDummySize);
	player.Draw(camera_);

	if (isComplete_) {
		GameSprites::tutorialCompletion.Draw(
			{ kPracticeWidth * 0.5f, kPracticeHeight * 0.5f },
			{ kPracticeWidth, kPracticeHeight }
		);
		const int cursorY = returnToTitleSelected_ ? 394 : 574;
		Novice::DrawBox(370, cursorY, 16, 16, 0.0f, WHITE, kFillModeSolid);
		Novice::ScreenPrintf(532, 660, "SPACE or A: Select");
		return;
	}

	const bool hasResult = qte.IsSuccess() || qte.IsFailed();
	if (!qte.IsPlaying() && !hasResult) {
		Novice::ScreenPrintf(470, 70, "1 / 3  NORMAL ATTACK");
		Novice::ScreenPrintf(360, 105, "WASD / Left stick: Move    K / A: Hit the dummy");
	} else {
		const bool isBeginner = qte.GetMode() == QTE_BEGINNER;
		Novice::ScreenPrintf(470, 70, isBeginner ? "2 / 3  BEGINNER" : "3 / 3  ADVANCED");
		Novice::ScreenPrintf(
			395, 105,
			isBeginner ? "Keyboard: A=K  B=L  X=J  Y=I"
			           : "Enter the direction with WASD or the left stick"
		);

		qte.Draw();

		if (hasResult) {
			const char* prompt = isBeginner ? "SPACE or A: Next - Advanced"
			                                : "SPACE or A: Finish practice";
			Novice::ScreenPrintf(420, 625, "%s", prompt);
		}
	}

	Novice::ScreenPrintf(470, 675, "ESC or BACK: Menu");
}
