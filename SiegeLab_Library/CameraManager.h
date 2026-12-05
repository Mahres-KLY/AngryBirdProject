#pragma once

#include "OrbitCamera.h"
#include "FreeCamera.h"
#include "ICameraController.h"
#include "InputController.h"
#include "raylib.h"

class CameraManager
{
	ICameraController* m_currentCamera = nullptr;
	OrbitCamera* m_OrbitCamera = nullptr;
	FreeCamera* m_FreeCamera = nullptr;


public:
	CameraManager();
	Camera3D getCamera();
	void update(InputSnapshot& snapshot, float duration);

};

