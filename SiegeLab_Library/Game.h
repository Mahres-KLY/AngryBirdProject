#ifndef SIEGELAB_LIBRARY_GAME_H_
#define SIEGELAB_LIBRARY_GAME_H_

#include "CameraManager.h"
#include "InputController.h"
#include "Launcher.h"
#include "physics_world.h"
#include "scene_objects.h"
#include "trajectory_predictor.h"

class Game
{
public:
    void Run();

private:
    void BuildLevel();
    void Update();
    void UpdatePredictionObstacles();
    void Draw();
    siege_lab::LauncherInput BuildLauncherInput(
        const InputSnapshot& _snapshot) const;

    InputController m_input_controller;
    CameraManager m_camera_manager;
    siege_lab::Launcher m_launcher;
    siege_lab::SceneObjects m_scene;
    siege_lab::PhysicsWorld m_world;
    siege_lab::TrajectoryPredictor m_predictor;
};

#endif 