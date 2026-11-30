#pragma once
#include "raylib.h"

enum class E_Keys {
	A = 0,
	Count
};

struct InputSnapshot
{
	bool A = false;
	bool E = false;
	bool W = false;
	bool S = false;
	bool D = false;

	bool keys[(int)E_Keys::Count];

	bool mouseLeft = false;
	Vector2 mouseDelta;
	Vector2 mousePosition;
};

class InputController
{
	int raylibKeys[(int)E_Keys::Count] = { KEY_A };

public:
	InputSnapshot capture();
};

