#pragma once
#include "raylib.h"

enum class E_Keys {
	A = 0,
	W = 1,
	S = 2,
	D = 3,
	Q = 4,
	E = 5,
	R = 6,
	Count
};

struct InputSnapshot
{
	bool keys[(int)E_Keys::Count];


	bool spacePressed = false;
	bool onePressed = false;
	bool twoPressed = false;

	bool mouseLeft = false;
	Vector2 mouseDelta;
	Vector2 mousePosition;
};

class InputController
{
	int raylibKeys[(int)E_Keys::Count] = { KEY_A, KEY_W, KEY_S,KEY_D, KEY_Q, KEY_E, KEY_R };

public:
	InputSnapshot capture();
};