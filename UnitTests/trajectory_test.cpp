#include "pch.h"

#include "projectile.h"
#include "physics_world.h"
#include "scene_objects.h"
#include "trajectory_predictor.h"

namespace siege_lab
{

    TEST(Trajectory, StartsAtLauncher)
    {
        TrajectoryPredictor predictor;
        StandardProjectile ghost;
        ghost.ConfigurePhysics();
        ghost.GetSphere().radius = 0.20;
        ghost.GetBody().setPosition(-8.0, 1.0, 0.0);
        ghost.GetBody().setVelocity(10.0, 5.0, 0.0);

        PredictionResult result = predictor.Predict(ghost, 120);

        EXPECT_NEAR(-8.0, result.positions[0].x, 1e-4);
        EXPECT_NEAR(1.0, result.positions[0].y, 1e-4);
        EXPECT_NEAR(0.0, result.positions[0].z, 1e-4);
    }

    TEST(Trajectory, StopsAtFirstGroundContact)
    {
        TrajectoryPredictor predictor;
        StandardProjectile ghost;
        ghost.ConfigurePhysics();
        ghost.GetSphere().radius = 0.50;
        ghost.GetBody().setPosition(0.0, 1.51, 0.0);
        ghost.GetBody().setVelocity(0.0, -1.0, 0.0);
        ghost.GetBody().setAcceleration(0.0, 0.0, 0.0);
        ghost.GetBody().setDamping(1.0, 1.0);

        PredictionResult result = predictor.Predict(ghost, 120);

        EXPECT_EQ(62, static_cast<int>(result.positions.size()));
        EXPECT_TRUE(result.contact.found);
        EXPECT_TRUE(result.contact.on_ground);
        EXPECT_NEAR(0.4933, result.positions.back().y, 0.005);
        EXPECT_NEAR(0.0, result.contact.point.y, 0.05);
    }

    TEST(Trajectory, DoesNotModifyPhysicsState)
    {
        SceneObjects scene;
        PhysicsWorld world;
        ShotSettings witness_settings;
        witness_settings.origin = cyclone::Vector3(-8.0, 1.0, 0.0);
        witness_settings.direction = cyclone::Vector3(12.0, 5.0, 0.0);
        witness_settings.speed = 1.0;
        EntityId witness_id = scene.SpawnProjectile(witness_settings);
        GameEntity* witness = scene.Get(witness_id);
        witness->RegisterPhysics(world, witness_id);

        TrajectoryPredictor predictor;
        StandardProjectile ghost;
        ghost.ConfigurePhysics();
        ghost.GetBody().setPosition(-8.0, 1.0, 0.0);
        ghost.GetBody().setVelocity(12.0, 5.0, 0.0);
        PredictionResult result = predictor.Predict(ghost, 20);

        EXPECT_EQ(21, static_cast<int>(result.positions.size()));
        EXPECT_NEAR(-8.0, witness->GetBody().getPosition().x, 1e-4);
        EXPECT_NEAR(1.0, witness->GetBody().getPosition().y, 1e-4);
        EXPECT_NEAR(12.0, witness->GetBody().getVelocity().x, 1e-4);
        EXPECT_NEAR(5.0, witness->GetBody().getVelocity().y, 1e-4);
        EXPECT_EQ(1, scene.GetLiveCount());
        EXPECT_EQ(1, world.GetRegistrationCount());
        EXPECT_EQ(0, world.GetLastContactCount());
    }

    TEST(Trajectory, StopsAtNearestObstacle)
    {
        TrajectoryPredictor predictor;
        predictor.AddBox(cyclone::Vector3(0.0, 1.0, 0.0),
            cyclone::Vector3(0.25, 0.25, 0.25));
        StandardProjectile ghost;
        ghost.ConfigurePhysics();
        ghost.GetSphere().radius = 0.20;
        ghost.GetBody().setPosition(-2.03, 1.0, 0.0);
        ghost.GetBody().setVelocity(3.0, 0.0, 0.0);
        ghost.GetBody().setAcceleration(0.0, 0.0, 0.0);
        ghost.GetBody().setDamping(1.0, 1.0);

        PredictionResult result = predictor.Predict(ghost, 120);

        EXPECT_TRUE(result.contact.found);
        EXPECT_FALSE(result.contact.on_ground);
        EXPECT_EQ(33, static_cast<int>(result.positions.size()));
        EXPECT_NEAR(-0.43, result.positions.back().x, 0.005);
    }

} 