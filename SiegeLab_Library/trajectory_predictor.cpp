#include "pch.h"

#include "trajectory_predictor.h"

#include <cyclone/contacts.h>

namespace siege_lab
{

    void TrajectoryPredictor::AddBox(const cyclone::Vector3& _center,
        const cyclone::Vector3& _half_size)
    {
        BoxShape shape;
        shape.center = _center;
        shape.half_size = _half_size;
        m_boxes.push_back(shape);
    }

    void TrajectoryPredictor::ClearBoxes()
    {
        m_boxes.clear();
    }

    PredictionResult TrajectoryPredictor::PredictShot(
        const ShotSettings& _settings) const
    {
        StandardProjectile standard_ghost;
        HeavyProjectile heavy_ghost;
        Projectile* ghost = &standard_ghost;
        if (_settings.projectile_kind == ProjectileKind::kHeavy)
        {
            ghost = &heavy_ghost;
        }
        ghost->ConfigurePhysics();
        ghost->Fire(_settings);
        return Predict(*ghost, kMaxGhostSteps);
    }

    PredictionResult TrajectoryPredictor::Predict(Projectile& _ghost,
        int _max_steps) const
    {
        cyclone::RigidBody& body = _ghost.GetBody();
        cyclone::CollisionSphere& sphere = _ghost.GetSphere();
        body.setCanSleep(false);

        PredictionResult result;
        result.positions.push_back(body.getPosition());

        for (int step = 0; step < _max_steps; ++step)
        {
            body.integrate(kGhostStep);
            sphere.calculateInternals();
            result.positions.push_back(body.getPosition());

            result.contact = FindFirstContact(sphere);
            if (result.contact.found)
            {
                return result;
            }
        }
        return result;
    }

    GhostContact TrajectoryPredictor::FindFirstContact(
        const cyclone::CollisionSphere& _sphere) const
    {
        for (const BoxShape& shape : m_boxes)
        {
            GhostContact contact = CheckBox(shape, _sphere);
            if (contact.found)
            {
                return contact;
            }
        }
        return CheckGround(_sphere);
    }

    GhostContact TrajectoryPredictor::CheckBox(
        const BoxShape& _shape, const cyclone::CollisionSphere& _sphere) const
    {
        cyclone::RigidBody box_body;
        box_body.setPosition(_shape.center);
        box_body.calculateDerivedData();

        cyclone::CollisionBox box;
        box.body = &box_body;
        box.halfSize = _shape.half_size;
        box.calculateInternals();

        cyclone::Contact contact;
        cyclone::CollisionData data;
        data.contactArray = &contact;
        data.friction = 0.0;
        data.restitution = 0.0;
        data.reset(1);

        GhostContact result;
        if (cyclone::CollisionDetector::boxAndSphere(box, _sphere, &data) > 0)
        {
            result.found = true;
            result.point = contact.contactPoint;
        }
        return result;
    }

    GhostContact TrajectoryPredictor::CheckGround(
        const cyclone::CollisionSphere& _sphere) const
    {
        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
        ground.offset = 0.0;

        cyclone::Contact contact;
        cyclone::CollisionData data;
        data.contactArray = &contact;
        data.friction = 0.0;
        data.restitution = 0.0;
        data.reset(1);

        GhostContact result;
        if (cyclone::CollisionDetector::sphereAndHalfSpace(_sphere, ground, &data) >0)
        {
            result.found = true;
            result.on_ground = true;
            result.point = contact.contactPoint;
        }
        return result;
    }

}  