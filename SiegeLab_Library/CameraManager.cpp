#include "CameraManager.h"
#include "FreeCamera.h"
#include "OrbitCamera.h"

CameraManager::CameraManager()
{

    m_FreeCamera = new FreeCamera;
    m_OrbitCamera = new OrbitCamera;

    m_currentCamera = m_OrbitCamera;
}

Camera3D CameraManager::getCamera()
{
    return m_currentCamera->getCamera3D();
}

void CameraManager::update(InputSnapshot& snapshot, float duration)
{
    if (IsKeyPressed(KEY_V)){
        if (m_currentCamera == m_OrbitCamera) {
            m_currentCamera = m_FreeCamera;
        }
        else {
            m_currentCamera = m_OrbitCamera;
        }
    }
    m_currentCamera->updateCamera(snapshot, duration);
}
