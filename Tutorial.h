#pragma once

class InputManager;
class QTESystem;

class Tutorial {
public:
	bool Update(const InputManager& input, QTESystem& qte);
	void Draw(const QTESystem& qte)const;
};