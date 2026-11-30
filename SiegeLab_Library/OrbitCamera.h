#pragma once

#include "ICameraController.h"
#include "raylib.h"

class OrbitCamera : public ICameraController
{
public:
	OrbitCamera();

private:
	Camera3D m_OrbitCamera;
	Camera2D m_orbitCamera;


	float m_yaw = 0.7f;
	float m_pitch = 0.7f;
	float rotationSpeed = 0.25f;
	float moveSpeed = 3.0f;
	float distance = 5;

	Vector2 cursorPosition = GetMousePosition();
	void updateCamera(InputSnapshot& snapshot, float duration) override;
	Camera3D getCamera3D() const override;
	void reset() override;
	std::string nom() const override;
};