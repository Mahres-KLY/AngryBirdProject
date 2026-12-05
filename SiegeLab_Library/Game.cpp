#include "pch.h"

#include "Game.h"

#include "raylib.h"

constexpr float   kCubeSize = 2.0f;
constexpr Vector3 kCubePosition = { 0.0f, 0.0f, 0.0f };

void Game::Run()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Hello Raylib");

    while (!WindowShouldClose())
    {
        Update();
        Draw();
    }

    CloseWindow();
}

void Game::Update()
{
    InputSnapshot snapshot = m_input_controller.capture();
    float frame_time = GetFrameTime();

    m_camera_manager.update(snapshot, frame_time);
    m_launcher.Update(BuildLauncherInput(snapshot), frame_time);

    if (snapshot.spacePressed)
    {
        siege_lab::ShotSettings settings = m_launcher.GetShotSettings();
        m_physics.Register(m_scene.SpawnProjectile(settings));
    }

    int step_count = m_physics.ConsumeFixedSteps(frame_time);
    for (int step = 0; step < step_count; ++step)
    {
        m_physics.Step();
    }
}

void Game::Draw()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(m_camera_manager.getCamera());
    DrawGrid(2000, 1.0f);
    DrawCube(kCubePosition, kCubeSize, kCubeSize, kCubeSize, RED);
    DrawCubeWires(kCubePosition, kCubeSize, kCubeSize, kCubeSize, MAROON);
    m_scene.ForEach([](siege_lab::GameEntity& _entity) { _entity.Draw(); });

    siege_lab::PredictionResult prediction =
        m_predictor.PredictShot(m_launcher.GetShotSettings());
    for (const cyclone::Vector3& point : prediction.positions)
    {
        Vector3 position = { static_cast<float>(point.x),
                            static_cast<float>(point.y),
                            static_cast<float>(point.z) };
        DrawSphere(position, 0.05f, GRAY);
    }
    EndMode3D();

    EndDrawing();
}

siege_lab::LauncherInput Game::BuildLauncherInput(
    const InputSnapshot& _snapshot) const
{
    siege_lab::LauncherInput input;
    input.turn_left = _snapshot.keys[static_cast<int>(E_Keys::A)];
    input.turn_right = _snapshot.keys[static_cast<int>(E_Keys::D)];
    input.aim_up = _snapshot.keys[static_cast<int>(E_Keys::W)];
    input.aim_down = _snapshot.keys[static_cast<int>(E_Keys::S)];
    input.speed_down = _snapshot.keys[static_cast<int>(E_Keys::Q)];
    input.speed_up = _snapshot.keys[static_cast<int>(E_Keys::E)];
    input.select_standard = _snapshot.onePressed;
    input.select_heavy = _snapshot.twoPressed;
    return input;
}