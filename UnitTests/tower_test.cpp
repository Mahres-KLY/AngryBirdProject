#include "pch.h"

#include <algorithm>
#include <cmath>

#include "block.h"
#include "level_builder.h"
#include "physics_world.h"
#include "projectile.h"
#include "scene_objects.h"

namespace siege_lab
{

double GetTiltDegrees(const cyclone::RigidBody& _body)
{
  double cos_half_angle = std::clamp(std::abs(_body.getOrientation().r),
                                     0.0, 1.0);
  return 2.0 * std::acos(cos_half_angle) * 180.0 / 3.14159265358979;
}

void AddGround(PhysicsWorld& _world)
{
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
  ground.offset = 0.0;
  _world.RegisterPlane(ground);
}

int CountPairContacts(const PhysicsWorld& _world, EntityId _a, EntityId _b)
{
  int count = 0;
  for (const ContactSnapshot& snapshot : _world.GetLastSnapshots())
  {
    if ((snapshot.first_id == _a && snapshot.second_id == _b) ||
        (snapshot.first_id == _b && snapshot.second_id == _a))
    {
      ++count;
    }
  }
  return count;
}

TEST(Tower, RemainsStandingAtRest)
{
  SceneObjects scene;
  PhysicsWorld world;
  AddGround(world);
  Tower tower = LevelBuilder().BuildPillarCube(scene, world);
  cyclone::RigidBody& pillar = scene.Get(tower.pillar_id)->GetBody();
  cyclone::RigidBody& cube = scene.Get(tower.cube_id)->GetBody();

  int contact_count = 0;
  double max_drift = 0.0;
  double max_tilt = 0.0;
  double max_vertical = 0.0;
  for (int step = 0; step < 780; ++step)
  {
    world.Step(kFixedStep);
    contact_count += world.GetLastContactCount();
    cyclone::Vector3 p = pillar.getPosition();
    cyclone::Vector3 c = cube.getPosition();
    max_drift = std::max({max_drift, std::hypot(p.x, p.z),
                          std::hypot(c.x, c.z)});
    max_tilt = std::max(max_tilt, GetTiltDegrees(pillar));
    max_vertical = std::max({max_vertical, std::abs(p.y - 1.5),
                             std::abs(c.y - 3.5)});
  }

  EXPECT_GE(contact_count, 1);
  EXPECT_GT(cube.getPosition().y, pillar.getPosition().y);
  EXPECT_LE(max_drift, 0.15);
  EXPECT_LE(max_tilt, 5.0);
  EXPECT_LE(max_vertical, 0.10);
}

TEST(Tower, BoxesCollideWithEachOther)
{
  SceneObjects scene;
  PhysicsWorld world;
  AddGround(world);
  Tower tower = LevelBuilder().BuildPillarCube(scene, world);
  cyclone::RigidBody& pillar = scene.Get(tower.pillar_id)->GetBody();
  cyclone::RigidBody& cube = scene.Get(tower.cube_id)->GetBody();
  cube.setPosition(0.0, 4.5, 0.0);
  cube.setVelocity(0.0, -2.0, 0.0);

  int pair_contacts = 0;
  double min_separation = 10.0;
  for (int step = 0; step < 120; ++step)
  {
    world.Step(kFixedStep);
    pair_contacts += CountPairContacts(world, tower.pillar_id, tower.cube_id);
    double separation = cube.getPosition().y - pillar.getPosition().y;
    min_separation = std::min(min_separation, separation);
  }

  EXPECT_GE(pair_contacts, 1);
  EXPECT_GT(cube.getPosition().y, pillar.getPosition().y);
  EXPECT_GE(min_separation, 1.8);
}

TEST(Tower, OffCenterHitProducesRotation)
{
  SceneObjects scene;
  PhysicsWorld world;
  AddGround(world);
  Tower tower = LevelBuilder().BuildPillarCube(scene, world);
  cyclone::RigidBody& pillar = scene.Get(tower.pillar_id)->GetBody();
  cyclone::RigidBody& cube = scene.Get(tower.cube_id)->GetBody();

  StandardProjectile projectile;
  projectile.ConfigurePhysics();
  projectile.GetBody().setPosition(-8.0, 1.1, 0.0);
  projectile.GetBody().setVelocity(16.0, 1.5, 0.0);
  EntityId projectile_id = {10, 0};
  projectile.RegisterPhysics(world, projectile_id);

  int hit_contacts = 0;
  double max_tilt = 0.0;
  double min_cube_height = 10.0;
  for (int step = 0; step < 600; ++step)
  {
    world.Step(kFixedStep);
    hit_contacts += CountPairContacts(world, projectile_id, tower.pillar_id);
    max_tilt = std::max(max_tilt, GetTiltDegrees(pillar));
    min_cube_height = std::min(min_cube_height, cube.getPosition().y);
  }

  EXPECT_GE(hit_contacts, 1);
  EXPECT_GE(max_tilt, 15.0);
  EXPECT_LE(min_cube_height, 1.0);
}

}
