#ifndef SIEGELAB_LIBRARY_LAUNCHER_H_
#define SIEGELAB_LIBRARY_LAUNCHER_H_

#include <cyclone/core.h>

namespace siege_lab
{

    enum class ProjectileKind
    {
        kStandard,
        kHeavy,
    };

    struct ShotSettings
    {
        cyclone::Vector3 origin;
        cyclone::Vector3 direction;
        double speed = 0.0;
        ProjectileKind projectile_kind = ProjectileKind::kStandard;
    };

    struct LauncherInput
    {
        bool turn_left = false;
        bool turn_right = false;
        bool aim_up = false;
        bool aim_down = false;
        bool speed_up = false;
        bool speed_down = false;
        bool select_standard = false;
        bool select_heavy = false;
    };

    class Launcher
    {
    public:
        void Update(const LauncherInput& _input, double _dt);
        void SetPitch(double _pitch);
        void SetYaw(double _yaw);
        void SetSpeed(double _speed);
        void SetProjectileKind(ProjectileKind _projectile_kind);
        double GetPitch() const { return m_pitch; }
        double GetYaw() const { return m_yaw; }
        double GetSpeed() const { return m_speed; }
        ProjectileKind GetProjectileKind() const { return m_projectile_kind; }
        cyclone::Vector3 GetOrigin() const;
        cyclone::Vector3 GetDirection() const;
        ShotSettings GetShotSettings() const;

    private:
        double GetMoveAxis(bool _positive_move,bool _negative_move) const;

        double m_pitch = 30.0;
        double m_yaw = 0.0;
        double m_speed = 15.0;
        ProjectileKind m_projectile_kind = ProjectileKind::kStandard;
    };

}  

#endif 