#ifndef SIEGELAB_LIBRARY_TRAJECTORY_PREDICTOR_H_
#define SIEGELAB_LIBRARY_TRAJECTORY_PREDICTOR_H_

#include <vector>

#include <cyclone/collide_fine.h>

#include "Launcher.h"
#include "projectile.h"

namespace siege_lab
{

    constexpr double kGhostStep = 1.0 / 60.0;
    constexpr int kMaxGhostSteps = 180;

    struct BoxShape
    {
        cyclone::Vector3 center;
        cyclone::Vector3 half_size;
    };

    struct GhostContact
    {
        bool found = false;
        bool on_ground = false;
        cyclone::Vector3 point;
    };

    struct PredictionResult
    {
        std::vector<cyclone::Vector3> positions;
        GhostContact contact;
    };

    class TrajectoryPredictor
    {
    public:
        void AddBox(const cyclone::Vector3& _center,
            const cyclone::Vector3& _half_size);
        void ClearBoxes();
        PredictionResult PredictShot(const ShotSettings& _settings) const;
        PredictionResult Predict(Projectile& _ghost, int _max_steps) const;

    private:
        GhostContact FindFirstContact(
            const cyclone::CollisionSphere& _sphere) const;
        GhostContact CheckBox(const BoxShape& _shape,
            const cyclone::CollisionSphere& _sphere) const;
        GhostContact CheckGround(const cyclone::CollisionSphere& _sphere) const;

        std::vector<BoxShape> m_boxes;
    };

}  

#endif 