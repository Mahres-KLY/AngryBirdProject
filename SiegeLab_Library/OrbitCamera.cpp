#include "OrbitCamera.h"
#include "InputController.h"
#include <iostream>

#include "raylib.h"
#include "raymath.h"

OrbitCamera::OrbitCamera()
{
    m_OrbitCamera.position = { 10.0f, 10.0f, 10.0f }; // Camera position
    m_OrbitCamera.target = { 0.0f, 0.0f, 0.0f };      // Camera looking at point
    m_OrbitCamera.up = { 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    m_OrbitCamera.fovy = 45.0f;                                // Camera field-of-view Y
    m_OrbitCamera.projection = CAMERA_PERSPECTIVE;             // Camera projection type
}

void OrbitCamera::updateCamera(InputSnapshot& snapshot, float duration)
{
    UpdateCamera(&m_OrbitCamera, CAMERA_ORBITAL);

    if (IsMouseButtonDown(0)) {
        Vector2 newPosition = GetMousePosition();

        m_yaw -= (newPosition.x - cursorPosition.x) * rotationSpeed;
        m_pitch -= (newPosition.y - cursorPosition.y) * rotationSpeed;

        if (m_pitch > 89)
            m_pitch = 89;
        if (m_pitch < 1)
            m_pitch = 1;
    }

    cursorPosition = GetMousePosition();
    
    Vector3 moveVec = { 0, 0, 0 };
    /*
    if (snapshot.keys[(int)E_Keys::W])
        moveVec.z = -moveSpeed * GetFrameTime();
    if (snapshot.keys[(int)E_Keys::S])
        moveVec.z = moveSpeed * GetFrameTime();
    if (snapshot.keys[(int)E_Keys::A])
        moveVec.x = -moveSpeed * GetFrameTime();
    if (snapshot.keys[(int)E_Keys::D])
        moveVec.x = moveSpeed * GetFrameTime();
    */

    // Zoom
    distance -= GetMouseWheelMove();
    if (distance < 1) distance = 1;

    Vector3 cameraPosition = { 0, 0, distance };

    Matrix tiltMat = MatrixRotateX(-m_pitch * DEG2RAD); // a matrix for the tilt rotation
    Matrix rotMat = MatrixRotateY(m_yaw * DEG2RAD); // a matrix for the plane rotation
    Matrix mat = MatrixMultiply(tiltMat, rotMat);

    cameraPosition = Vector3Transform(cameraPosition, mat);
    moveVec = Vector3Transform(moveVec, rotMat);

    m_OrbitCamera.target = Vector3Add(m_OrbitCamera.target, moveVec);
    m_OrbitCamera.position = Vector3Add(m_OrbitCamera.target, cameraPosition);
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
