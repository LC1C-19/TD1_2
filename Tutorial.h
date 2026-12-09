#pragma once

#include "Camera.h"

class InputManager;
class Map;
class Player;
class QTESystem;

class Tutorial {
public:
	void Initialize(Player& player, QTESystem& qte);
	bool Update(const InputManager& input, const Map& map, Player& player, QTESystem& qte);
	void Draw(const Player& player, const QTESystem& qte) const;

private:
	Camera camera_;
	bool hasHitPracticeDummy_ = false;
	bool isComplete_ = false;
	bool returnToTitleSelected_ = true;
};
