#include "Tutorial.h"
#include "inputManager.h"
#include "QTESystem.h"
#include "GameSprites.h"

#include <Novice.h>

bool Tutorial::Update(const InputManager& input, QTESystem& qte) {
	if (qte.IsPlaying()) {
		qte.Update(input);
		return false;
	}
	if (!input.IsKeyTrigger(DIK_SPACE) &&
		!input.IsButtonTrigger(XINPUT_GAMEPAD_A)) {
		return false;
	}
	const bool hasResult = qte.IsSuccess() || qte.IsFailed();

	if (!hasResult) {
		qte.Start(QTE_BEGINNER);
	} else if (qte.GetMode() == QTE_BEGINNER) {
		qte.Start(QTE_ADVANCED);
	} else {
		return true;
	}
	return false;
}

void Tutorial::Draw(const QTESystem& qte) const {
    const bool isBeginner = qte.GetMode() == QTE_BEGINNER;

    Novice::ScreenPrintf(
        470, 70, isBeginner ? "1 / 2  BEGINNER" : "2 / 2  ADVANCED"
    );
    Novice::ScreenPrintf(
        395, 105,
        isBeginner ? "Keyboard: A=K  B=L  X=J  Y=I"
        : "Move with WASD or the left stick"
    );

    GameSprites::practiceDummy.Draw({ 160.0f, 355.0f }, { 80.0f, 80.0f });
    qte.Draw();

    if (!qte.IsPlaying()) {
        const bool hasResult = qte.IsSuccess() || qte.IsFailed();
        const char* prompt = "SPACE or A: Start practice";

        if (hasResult) {
            prompt = isBeginner ? "SPACE or A: Next - Advanced"
                : "SPACE or A: Return to title";
        }

        Novice::ScreenPrintf(420, 540, "%s", prompt);
    }

    Novice::ScreenPrintf(470, 575, "ESC or BACK: Menu");
}