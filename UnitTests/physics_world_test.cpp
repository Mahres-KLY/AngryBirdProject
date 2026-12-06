#include "pch.h"

#include <array>

#include "block.h"
#include "physics_world.h"
#include "projectile.h"
#include "scene_objects.h"

namespace siege_lab
{

cyclone::CollisionPlane MakeGround()
{
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
  ground.offset = 0.0;
  return ground;
}

void MakeFreeSphere(StandardProjectile& _sphere, double _radius)
{
  _sphere.ConfigurePhysics();
  _sphere.GetSphere().radius = _radius;
  _sphere.GetBody().setDamping(1.0, 1.0);
  _sphere.GetBody().setCanSleep(false);
}

TEST(PhysicsWorld, RegisterBorrowsObject)
{
  SceneObjects scene;
  PhysicsWorld world;
  EntityId id = scene.CreateEntity<StandardProjectile>();
  cyclone::RigidBody* body_address = &scene.Get(id)->GetBody();

  EXPECT_EQ(0, world.GetRegistrationCount());
  scene.Get(id)->RegisterPhysics(world, id);
  EXPECT_EQ(1, world.GetRegistrationCount());
  world.UnregisterObject(id);
  EXPECT_EQ(0, world.GetRegistrationCount());

  ASSERT_NE(nullptr, scene.Get(id));
  EXPECT_EQ(body_address, &scene.Get(id)->GetBody());
}

TEST(PhysicsWorld, StepUsesCyclone)
{
  PhysicsWorld world;
  StandardProjectile world_sphere;
  StandardProjectile direct_sphere;
  MakeFreeSphere(world_sphere, 0.28);
  MakeFreeSphere(direct_sphere, 0.28);
  world_sphere.GetBody().setPosition(0.0, 20.0, 0.0);
  direct_sphere.GetBody().setPosition(0.0, 20.0, 0.0);
  world_sphere.RegisterPhysics(world, EntityId{0, 0});

  for (int step = 0; step < 60; ++step)
  {
    world.Step(kFixedStep);
    direct_sphere.GetBody().integrate(kFixedStep);
    direct_sphere.GetSphere().calculateInternals();
  }

  cyclone::Vector3 a = world_sphere.GetBody().getPosition();
  cyclone::Vector3 b = direct_sphere.GetBody().getPosition();
  EXPECT_NEAR(a.y, b.y, 1e-4);
  EXPECT_NEAR(world_sphere.GetBody().getVelocity().y,
              direct_sphere.GetBody().getVelocity().y, 1e-4);
  EXPECT_NEAR(-9.81, world_sphere.GetBody().getVelocity().y, 0.05);
}

TEST(PhysicsWorld, RegisteredColliderIsUsed)
{
  PhysicsWorld world;
  world.RegisterPlane(MakeGround());
  StandardProjectile sphere;
  MakeFreeSphere(sphere, 0.5);
  sphere.GetBody().setPosition(0.0, 0.45, 0.0);
  sphere.GetBody().setAcceleration(0.0, 0.0, 0.0);
  EntityId id = {0, 0};

  sphere.RegisterPhysics(world, id);
  world.Step(kFixedStep);
  int registered_contacts = world.GetLastContactCount();

  world.UnregisterObject(id);
  sphere.GetBody().setPosition(0.0, 0.45, 0.0);
  world.Step(kFixedStep);

  EXPECT_GE(registered_contacts, 1);
  EXPECT_EQ(0, world.GetLastContactCount());
}

TEST(PhysicsWorld, NoDoubleIntegrationAfterMerge)
{
  PhysicsWorld world;
  StandardProjectile sphere;
  MakeFreeSphere(sphere, 0.28);
  sphere.GetBody().setPosition(0.0, 10.0, 0.0);
  sphere.GetBody().setVelocity(1.0, 0.0, 0.0);
  sphere.GetBody().setAcceleration(0.0, 0.0, 0.0);
  sphere.RegisterPhysics(world, EntityId{0, 0});

  for (int step = 0; step < 60; ++step)
  {
    world.Step(kFixedStep);
  }

  EXPECT_NEAR(1.0, sphere.GetBody().getPosition().x, 0.001);
}

TEST(PhysicsWorld, UnregisterBeforeDeletion)
{
  SceneObjects scene;
  PhysicsWorld world;
  world.RegisterPlane(MakeGround());
  ShotSettings settings;
  settings.origin = cyclone::Vector3(0.0, 0.2, 0.0);
  settings.direction = cyclone::Vector3(0.0, -1.0, 0.0);
  settings.speed = 1.0;
  EntityId id = scene.SpawnProjectile(settings);
  scene.Get(id)->RegisterPhysics(world, id);
  world.Step(kFixedStep);

  world.UnregisterObject(id);
  scene.Destroy(id);
  world.Step(kFixedStep);

  EXPECT_EQ(0, world.GetRegistrationCount());
  EXPECT_EQ(nullptr, scene.Get(id));
  EXPECT_EQ(0, world.GetLastContactCount());
}

TEST(PhysicsWorld, ContactBufferNeverOverflows)
{
  CageBlock box;
  box.ConfigurePhysics();
  box.GetBody().setPosition(0.0, -2.0, 0.0);
  box.GetBody().calculateDerivedData();
  box.GetBox().calculateInternals();
  cyclone::CollisionPlane ground = MakeGround();

  std::array<cyclone::Contact, 6> contacts;
  contacts[4].penetration = 123.0;
  contacts[5].penetration = 456.0;
  cyclone::CollisionData data;
  data.contactArray = contacts.data();
  data.friction = 0.5;
  data.restitution = 0.0;
  data.reset(4);

  cyclone::CollisionDetector::boxAndHalfSpace(box.GetBox(), ground, &data);

  EXPECT_EQ(4, static_cast<int>(data.contactCount));
  EXPECT_EQ(0, data.contactsLeft);
  EXPECT_DOUBLE_EQ(123.0, contacts[4].penetration);
  EXPECT_DOUBLE_EQ(456.0, contacts[5].penetration);

  PhysicsWorld world(4);
  world.RegisterPlane(ground);
  PillarBlock pillar;
  pillar.ConfigurePhysics();
  pillar.GetBody().setPosition(0.0, -2.0, 0.0);
  pillar.RegisterPhysics(world, EntityId{0, 0});
  StandardProjectile sphere;
  MakeFreeSphere(sphere, 0.5);
  sphere.GetBody().setPosition(5.0, 0.2, 0.0);
  sphere.RegisterPhysics(world, EntityId{1, 0});
  world.Step(kFixedStep);

  EXPECT_EQ(4, world.GetLastContactCount());
  EXPECT_FALSE(world.IsCoverageComplete());
}

}
