#include "InputController.h"
#include "raylib.h"

InputSnapshot InputController::capture()
{
	InputSnapshot snapshot;

	for (int i = 0; i < (int)E_Keys::Count; ++i)
		snapshot.keys[i] = IsKeyDown(raylibKeys[i]);

	if (IsKeyDown(KEY_E)) snapshot.E = true;
	if (IsKeyDown(KEY_A)) snapshot.A = true;
	if (IsKeyDown(KEY_W)) snapshot.W = true;
	if (IsKeyDown(KEY_S)) snapshot.S = true;
	if (IsKeyDown(KEY_D)) snapshot.D = true;
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) snapshot.mouseLeft = true;

	snapshot.mouseDelta = GetMouseDelta();
	snapshot.mousePosition = GetMousePosition();

	return snapshot;
}
