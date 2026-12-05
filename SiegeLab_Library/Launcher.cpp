#include "pch.h"

#include "Launcher.h"

#include <algorithm>
#include <cmath>

namespace siege_lab
{

    constexpr double kMaxPitch = 55.0;
    constexpr double kMinPitch = 5.0;
    constexpr double kMaxYaw = 30.0;
    constexpr double kMinYaw = -30.0;
    constexpr double kMaxSpeed = 22.0;
    constexpr double kMinSpeed = 8.0;
    constexpr double kAngleRate = 45.0;
    constexpr double kSpeedRate = 5.0;
    constexpr double kDegreesToRadians = 3.14159265358979 / 180.0;

    void Launcher::Update(const LauncherInput& _input, double _dt)
    {
        double pitch_axis = GetMoveAxis(_input.aim_up, _input.aim_down);
        double yaw_axis = GetMoveAxis(_input.turn_right, _input.turn_left);
        double speed_axis = GetMoveAxis(_input.speed_up, _input.speed_down);

        SetPitch(m_pitch + pitch_axis * kAngleRate * _dt);
        SetYaw(m_yaw + yaw_axis * kAngleRate * _dt);
        SetSpeed(m_speed + speed_axis * kSpeedRate * _dt);

        if (_input.select_standard)
        {
            m_projectile_kind = ProjectileKind::kStandard;
        }
        if (_input.select_heavy)
        {
            m_projectile_kind = ProjectileKind::kHeavy;
        }
    }

    void Launcher::SetPitch(double _pitch)
    {
        m_pitch = std::clamp(_pitch, kMinPitch, kMaxPitch);
    }

    void Launcher::SetYaw(double _yaw)
    {
        m_yaw = std::clamp(_yaw, kMinYaw, kMaxYaw);
    }

    void Launcher::SetSpeed(double _speed)
    {
        m_speed = std::clamp(_speed, kMinSpeed, kMaxSpeed);
    }

    void Launcher::SetProjectileKind(ProjectileKind _projectile_kind)
    {
        m_projectile_kind = _projectile_kind;
    }

    cyclone::Vector3 Launcher::GetOrigin() const
    {
        return cyclone::Vector3(-8.0, 1.0, 0.0);
    }

    cyclone::Vector3 Launcher::GetDirection() const
    {
        double pitch = m_pitch * kDegreesToRadians;
        double yaw = m_yaw * kDegreesToRadians;

        double x = std::cos(pitch) * std::cos(yaw);
        double y = std::sin(pitch);
        double z = std::cos(pitch) * std::sin(yaw);

        return cyclone::Vector3(x, y, z);
    }

    ShotSettings Launcher::GetShotSettings() const
    {
        ShotSettings settings;
        settings.origin = GetOrigin();
        settings.direction = GetDirection();
        settings.speed = m_speed;
        settings.projectile_kind = m_projectile_kind;
        return settings;
    }

    double Launcher::GetMoveAxis(bool _positive_move, bool _negative_move) const
    {
        double axis = 0.0;
        if (_positive_move)
        {
            axis += 1.0;
        }
        if (_negative_move)
        {
            axis -= 1.0;
        }
        return axis;
    }

}  