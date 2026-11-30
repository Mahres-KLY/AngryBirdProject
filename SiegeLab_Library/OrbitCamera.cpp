#include "OrbitCamera.h"
#include <iostream>

#include "raylib.h"
#include "raymath.h"

OrbitCamera::OrbitCamera()
{
    m_OrbitCamera.position = { 0.0f, 0.0f, 5.0f }; // Camera position
    m_OrbitCamera.target = { 1.0f, 1.0f, 0.0f };      // Camera looking at point
    m_orbitCamera.rotation = { 1 };                    // Camera2D 
    m_OrbitCamera.up = { 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    m_OrbitCamera.fovy = 45.0f;                                // Camera field-of-view Y
    m_OrbitCamera.projection = CAMERA_PERSPECTIVE;             // Camera projection type
}

void OrbitCamera::updateCamera(InputSnapshot& snapshot, float duration)
{
    if (IsMouseButtonDown(0)) {
        Vector2 newPosition = GetMousePosition();

        m_orbitCamera.rotation += (newPosition.x - cursorPosition.x) * rotationSpeed;
        m_orbitCamera.rotation += (newPosition.y - cursorPosition.y) * rotationSpeed;
    }

    cursorPosition = GetMousePosition();

    Vector3 moveVec = { 0, 0, 0 };
    if (IsKeyDown(KEY_A))
        moveVec.x = -moveSpeed * GetFrameTime();
    if (IsKeyDown(KEY_D))
        moveVec.x = moveSpeed * GetFrameTime();

    distance += GetMouseWheelMove();
    if (distance < 1) distance = 1;

    Matrix tiltMat = MatrixRotateX(m_orbitCamera.rotation * GetFrameTime()); // a matrix for the tilt rotation
    Matrix rotMat = MatrixRotateY(m_orbitCamera.rotation * GetFrameTime()); // a matrix for the plane rotation
    Matrix mat = MatrixMultiply(tiltMat, rotMat);

    m_OrbitCamera.position = Vector3Transform(m_OrbitCamera.position, mat);
    moveVec = Vector3Transform(moveVec, rotMat);

    m_OrbitCamera.target = Vector3Add(m_OrbitCamera.target, moveVec);
    m_OrbitCamera.position = Vector3Add(m_OrbitCamera.target, m_OrbitCamera.position);
}


Camera3D OrbitCamera::getCamera3D() const
{
    return m_OrbitCamera;
}

void OrbitCamera::reset()
{
}

std::string OrbitCamera::nom() const
{
    return std::string();
}
