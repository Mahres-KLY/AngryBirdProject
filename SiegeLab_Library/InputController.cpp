#include "InputController.h"
#include "raylib.h"

InputSnapshot InputController::capture()
{
	InputSnapshot snapshot;

	for (int i = 0; i < (int)E_Keys::Count; ++i)
		snapshot.keys[i] = IsKeyDown(raylibKeys[i]);


	snapshot.spacePressed = IsKeyPressed(KEY_SPACE);
	snapshot.onePressed = IsKeyPressed(KEY_ONE);
	snapshot.twoPressed = IsKeyPressed(KEY_TWO);

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) snapshot.mouseLeft = true;

	snapshot.mouseDelta = GetMouseDelta();
	snapshot.mousePosition = GetMousePosition();

	return snapshot;
}