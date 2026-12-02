#ifndef SIEGELAB_LIBRARY_GAME_H_
#define SIEGELAB_LIBRARY_GAME_H_

#include "CameraManager.h"
#include "InputController.h"
#include "Launcher.h"
#include "scene_objects.h"
#include "temporary_physics.h"
#include "trajectory_predictor.h"

class Game
{
public:
    void Run();

private:
    void Update();
    void Draw();
    siege_lab::LauncherInput BuildLauncherInput(
        const InputSnapshot& _snapshot) const;

    InputController m_input_controller;
    CameraManager m_camera_manager;
    siege_lab::Launcher m_launcher;
    siege_lab::SceneObjects m_scene;
    siege_lab::TemporaryPhysics m_physics;
    siege_lab::TrajectoryPredictor m_predictor;
};

#endif 