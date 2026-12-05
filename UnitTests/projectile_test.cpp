#include "pch.h"

#include "Launcher.h"
#include "projectile.h"
#include "temporary_physics.h"

namespace siege_lab
{

    TEST(Projectile, InitialVelocityMatchesAim)
    {
        Launcher launcher;
        launcher.SetYaw(0.0);
        launcher.SetPitch(30.0);
        launcher.SetSpeed(20.0);
        StandardProjectile projectile;
        projectile.ConfigurePhysics();

        projectile.Fire(launcher.GetShotSettings());
        cyclone::Vector3 velocity = projectile.GetBody().getVelocity();

        EXPECT_NEAR(17.3205, velocity.x, 1e-3);
        EXPECT_NEAR(10.0000, velocity.y, 1e-3);
        EXPECT_NEAR(0.0000, velocity.z, 1e-3);
    }

    TEST(Projectile, FallsUnderGravity)
    {
        StandardProjectile projectile;
        projectile.ConfigurePhysics();
        cyclone::RigidBody& body = projectile.GetBody();
        body.setPosition(0.0, 20.0, 0.0);
        body.setDamping(1.0, 1.0);
        body.setCanSleep(false);

        for (int step = 0; step < 60; ++step)
        {
            body.integrate(kFixedStep);
        }

        EXPECT_NEAR(-9.81, body.getVelocity().y, 0.05);
        EXPECT_NEAR(15.01, body.getPosition().y, 0.10);
    }

    TEST(Projectile, DoesNotCrossGround)
    {
        TemporaryPhysics physics;
        StandardProjectile projectile;
        projectile.ConfigurePhysics();
        projectile.GetSphere().radius = 0.5;
        projectile.GetBody().setPosition(0.0, 3.0, 0.0);
        physics.Register(&projectile);

        for (int step = 0; step < 180; ++step)
        {
            physics.Step();
        }

        EXPECT_GE(physics.GetTotalContacts(), 1);
        EXPECT_NEAR(0.5, projectile.GetBody().getPosition().y, 0.1);
    }

    struct SimulationResult
    {
        cyclone::Vector3 position;
        cyclone::Vector3 velocity;
        int              step_count = 0;
    };

    SimulationResult SimulateAtFps(int _frame_count, double _fps)
    {
        TemporaryPhysics physics;
        StandardProjectile projectile;
        projectile.ConfigurePhysics();
        cyclone::RigidBody& body = projectile.GetBody();
        body.setPosition(0.0, 50.0, 0.0);
        body.setVelocity(10.0, 0.0, 0.0);
        body.setDamping(1.0, 1.0);
        body.setCanSleep(false);
        physics.Register(&projectile);

        SimulationResult result;
        for (int frame = 0; frame < _frame_count; ++frame)
        {
            int step_count = physics.ConsumeFixedSteps(1.0 / _fps);
            for (int step = 0; step < step_count; ++step)
            {
                physics.Step();
                ++result.step_count;
            }
        }
        result.position = body.getPosition();
        result.velocity = body.getVelocity();
        return result;
    }

    TEST(Projectile, IsIndependentOfRenderFPS)
    {
        SimulationResult slow = SimulateAtFps(60, 30.0);
        SimulationResult fast = SimulateAtFps(288, 144.0);

        EXPECT_EQ(120, slow.step_count);
        EXPECT_EQ(120, fast.step_count);
        EXPECT_NEAR(slow.position.x, fast.position.x, 1e-4);
        EXPECT_NEAR(slow.position.y, fast.position.y, 1e-4);
        EXPECT_NEAR(slow.velocity.y, fast.velocity.y, 1e-4);
        EXPECT_NEAR(20.0, slow.position.x, 0.01);
        EXPECT_NEAR(-19.62, slow.velocity.y, 0.01);
    }

} 