#include "pch.h"

#include "temporary_physics.h"

namespace siege_lab
{

    constexpr int kResolverIterations = 100;
    constexpr double kFriction = 0.5;
    constexpr double kRestitution = 0.0;
    constexpr double kContactTolerance = 0.1;
    constexpr double kTimeEpsilon = 1e-9;

    TemporaryPhysics::TemporaryPhysics() : m_resolver(kResolverIterations)
    {
        m_ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
        m_ground.offset = 0.0;
        m_collision_data.contactArray = m_contacts.data();
        m_collision_data.friction = kFriction;
        m_collision_data.restitution = kRestitution;
        m_collision_data.tolerance = kContactTolerance;
        m_collision_data.reset(kMaxContacts);
    }

    void TemporaryPhysics::Register(Projectile* _projectile)
    {
        m_projectiles.push_back(_projectile);
    }

    int TemporaryPhysics::ConsumeFixedSteps(double _frame_time)
    {
        m_accumulator += _frame_time;
        int step_count = 0;
        while (m_accumulator >= kFixedStep - kTimeEpsilon)
        {
            m_accumulator -= kFixedStep;
            ++step_count;
        }
        return step_count;
    }

    void TemporaryPhysics::Step()
    {
        for (Projectile* projectile : m_projectiles)
        {
            StepProjectile(*projectile);
        }
    }

    void TemporaryPhysics::StepProjectile(Projectile& _projectile)
    {
        cyclone::RigidBody& body = _projectile.GetBody();
        cyclone::CollisionSphere& sphere = _projectile.GetSphere();

        body.integrate(kFixedStep);
        sphere.calculateInternals();

        m_collision_data.reset(kMaxContacts);
        cyclone::CollisionDetector::sphereAndHalfSpace(sphere, m_ground, &m_collision_data);

        int contact_count = static_cast<int>(m_collision_data.contactCount);
        if (contact_count > 0)
        {
            m_total_contacts += contact_count;
            m_resolver.resolveContacts(
            m_collision_data.contactArray, contact_count, kFixedStep);
            body.calculateDerivedData();
            sphere.calculateInternals();
        }
    }

} 