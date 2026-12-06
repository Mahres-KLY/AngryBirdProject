#include "pch.h"

#include <vector>

#include <cyclone/contacts.h>

#include "collision_events.h"
#include "level_builder.h"
#include "physics_world.h"
#include "projectile.h"
#include "scene_objects.h"

namespace siege_lab
{

constexpr EntityId kIdA = {1, 1};
constexpr EntityId kIdB = {2, 1};
constexpr EntityId kIdC = {3, 1};

ContactSnapshot MakeSnapshot(EntityId _first, EntityId _second, double _speed)
{
  ContactSnapshot snapshot;
  snapshot.first_id = _first;
  snapshot.second_id = _second;
  snapshot.normal = cyclone::Vector3(-1.0, 0.0, 0.0);
  snapshot.closing_speed = _speed;
  return snapshot;
}

std::vector<ContactSnapshot> Pair(double _speed)
{
  return {MakeSnapshot(kIdA, kIdB, _speed)};
}

std::vector<ContactSnapshot> NoContact()
{
  return {};
}

class CountingListener : public ICollisionListener
{
 public:
  void OnCollision(const CollisionEvent& _event) override { ++m_count; }
  int  GetCount() const { return m_count; }

 private:
  int m_count = 0;
};

TEST(CollisionEvent, ContactProducesEnter)
{
  CollisionEventGenerator generator;
  ContactSnapshot snapshot = MakeSnapshot(kIdA, kIdB, 4.0);
  snapshot.point = cyclone::Vector3(1.0, 1.0, 0.0);

  std::vector<CollisionEvent> events = generator.Generate({snapshot}, true, 12);

  ASSERT_EQ(1, static_cast<int>(events.size()));
  EXPECT_EQ(CollisionEventType::kEnter, events[0].type);
  EXPECT_NEAR(4.0, events[0].impact_speed, 0.001);
  EXPECT_EQ(kIdA, events[0].first_id);
  EXPECT_EQ(kIdB, events[0].second_id);
  EXPECT_NEAR(1.0, events[0].point.x, 1e-4);
  EXPECT_NEAR(-1.0, events[0].normal.x, 1e-4);
  EXPECT_EQ(12, events[0].step);
}

TEST(CollisionEvent, NoContactProducesNoEvent)
{
  CollisionEventGenerator generator;
  int event_count = 0;

  for (int step = 1; step <= 10; ++step)
  {
    event_count += static_cast<int>(
        generator.Generate(NoContact(), true, step).size());
  }

  EXPECT_EQ(0, event_count);
}

TEST(CollisionEvent, FourContactsGiveOnePair)
{
  CollisionEventGenerator generator;
  std::vector<ContactSnapshot> snapshots;
  double speeds[4] = {1.0, 2.0, 4.0, 3.0};
  for (int index = 0; index < 4; ++index)
  {
    ContactSnapshot snapshot = MakeSnapshot(kIdA, kWorldGroundId,
                                            speeds[index]);
    snapshot.point = cyclone::Vector3(index, 1.0, 0.0);
    snapshots.push_back(snapshot);
  }

  std::vector<CollisionEvent> events = generator.Generate(snapshots, true, 8);

  ASSERT_EQ(1, static_cast<int>(events.size()));
  EXPECT_NEAR(4.0, events[0].impact_speed, 0.001);
  EXPECT_NEAR(2.0, events[0].point.x, 1e-4);
}

TEST(CollisionEvent, EnterThenExitOnly)
{
  CollisionEventGenerator generator;
  std::vector<std::vector<ContactSnapshot>> steps = {
      Pair(4.0), Pair(0.05), Pair(0.05), Pair(0.05), NoContact(), NoContact()};
  std::vector<CollisionEvent> all_events;

  for (int step = 0; step < 6; ++step)
  {
    for (const CollisionEvent& event :
         generator.Generate(steps[step], true, step + 1))
    {
      all_events.push_back(event);
    }
  }

  ASSERT_EQ(2, static_cast<int>(all_events.size()));
  EXPECT_EQ(CollisionEventType::kEnter, all_events[0].type);
  EXPECT_EQ(1, all_events[0].step);
  EXPECT_EQ(CollisionEventType::kExit, all_events[1].type);
  EXPECT_EQ(4, all_events[1].step);
}

TEST(CollisionEvent, PairOrderingIsStable)
{
  CollisionEventGenerator generator;
  ContactSnapshot reversed = MakeSnapshot(kIdB, kIdA, 4.0);
  reversed.normal = cyclone::Vector3(1.0, 0.0, 0.0);

  std::vector<CollisionEvent> first = generator.Generate(Pair(4.0), true, 1);
  std::vector<CollisionEvent> second = generator.Generate({reversed}, true, 2);

  EXPECT_EQ(1, static_cast<int>(first.size()));
  EXPECT_EQ(0, static_cast<int>(second.size()));
}

TEST(CollisionEvent, GroundHasNoBodyPointer)
{
  PhysicsWorld world;
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
  ground.offset = 0.0;
  world.RegisterPlane(ground);
  StandardProjectile sphere;
  sphere.ConfigurePhysics();
  sphere.GetBody().setPosition(0.0, 0.3, 0.0);
  sphere.GetBody().setVelocity(0.0, -3.0, 0.0);
  sphere.GetBody().setAcceleration(0.0, 0.0, 0.0);
  sphere.GetBody().setDamping(1.0, 1.0);
  EntityId id = {4, 2};
  sphere.RegisterPhysics(world, id);

  world.Step(kFixedStep);
  const std::vector<CollisionEvent>& events = world.GetLastEvents();

  ASSERT_EQ(1, static_cast<int>(events.size()));
  EXPECT_EQ(CollisionEventType::kEnter, events[0].type);
  EXPECT_EQ(kWorldGroundId, events[0].first_id);
  EXPECT_EQ(id, events[0].second_id);
  EXPECT_NEAR(3.0, events[0].impact_speed, 0.01);
}

TEST(CollisionEvent, ResetInvalidatesPreviousPairs)
{
  CollisionEventGenerator generator;
  EntityId new_a = {1, 2};
  EntityId new_b = {2, 2};

  std::vector<CollisionEvent> old_events = generator.Generate(Pair(4.0), true,
                                                              1);
  generator.Reset();
  std::vector<CollisionEvent> new_events = generator.Generate(
      {MakeSnapshot(new_a, new_b, 4.0)}, true, 1);
  std::vector<CollisionEvent> later = generator.Generate(NoContact(), true, 2);

  ASSERT_EQ(1, static_cast<int>(old_events.size()));
  ASSERT_EQ(1, static_cast<int>(new_events.size()));
  EXPECT_EQ(new_a, new_events[0].first_id);
  EXPECT_EQ(0, static_cast<int>(later.size()));
}

TEST(CollisionEvent, RealCycloneContactIsPublished)
{
  PhysicsWorld world;
  StandardProjectile first;
  StandardProjectile second;
  first.ConfigurePhysics();
  second.ConfigurePhysics();
  first.GetSphere().radius = 0.5;
  second.GetSphere().radius = 0.5;
  first.GetBody().setPosition(0.0, 1.0, 0.0);
  second.GetBody().setPosition(0.0, 1.0, 0.8);
  first.GetBody().setVelocity(0.0, 0.0, 2.0);
  second.GetBody().setVelocity(0.0, 0.0, -1.0);
  first.GetBody().setAcceleration(0.0, 0.0, 0.0);
  second.GetBody().setAcceleration(0.0, 0.0, 0.0);
  first.GetBody().setDamping(1.0, 1.0);
  second.GetBody().setDamping(1.0, 1.0);
  first.RegisterPhysics(world, kIdA);
  second.RegisterPhysics(world, kIdB);

  world.Step(kFixedStep);
  const std::vector<CollisionEvent>& events = world.GetLastEvents();

  EXPECT_GE(world.GetLastContactCount(), 1);
  ASSERT_EQ(1, static_cast<int>(events.size()));
  EXPECT_EQ(CollisionEventType::kEnter, events[0].type);
  EXPECT_NEAR(3.0, events[0].impact_speed, 0.01);
}

TEST(CollisionEvent, DispatcherNotifiesSubscribers)
{
  CollisionEventDispatcher dispatcher;
  CountingListener first;
  CountingListener second;
  dispatcher.Subscribe(&first);
  int second_token = dispatcher.Subscribe(&second);
  CollisionEvent enter;
  CollisionEvent exit;
  exit.type = CollisionEventType::kExit;

  dispatcher.Publish({enter});
  EXPECT_EQ(1, first.GetCount());
  EXPECT_EQ(1, second.GetCount());

  dispatcher.Unsubscribe(second_token);
  dispatcher.Publish({exit});
  EXPECT_EQ(2, first.GetCount());
  EXPECT_EQ(1, second.GetCount());
}

void PrepareBody(cyclone::RigidBody& _body, const cyclone::Vector3& _position)
{
  cyclone::Matrix3 inertia;
  inertia.setBlockInertiaTensor(cyclone::Vector3(0.5, 0.5, 0.5), 1.0);
  _body.setMass(1.0);
  _body.setInertiaTensor(inertia);
  _body.setPosition(_position);
  _body.setDamping(1.0, 1.0);
  _body.setAcceleration(0.0, 0.0, 0.0);
  _body.setAwake(true);
  _body.setCanSleep(false);
  _body.calculateDerivedData();
}

cyclone::Contact MakeContact(cyclone::RigidBody* _body,
                             const cyclone::Vector3& _point)
{
  cyclone::Contact contact;
  contact.contactPoint = _point;
  contact.contactNormal = cyclone::Vector3(1.0, 0.0, 0.0);
  contact.penetration = 0.01;
  contact.setBodyData(_body, nullptr, 0.0, 0.0);
  return contact;
}

TEST(CyclonePatch, ClosingSpeedIsExposed)
{
  cyclone::RigidBody body;
  PrepareBody(body, cyclone::Vector3(0.0, 0.0, 0.0));
  body.setVelocity(-4.0, 0.0, 0.0);
  cyclone::Contact contact = MakeContact(&body, cyclone::Vector3(0, 0, 0));
  cyclone::ContactResolver resolver(10);
  int calls = 0;
  double observed_speed = 0.0;
  resolver.setObserver(
      [&calls, &observed_speed](const cyclone::Contact* _contacts,
                                unsigned _count) {
        ++calls;
        observed_speed = _contacts[0].getClosingSpeed();
      });

  resolver.resolveContacts(&contact, 1, kFixedStep);

  EXPECT_EQ(1, calls);
  EXPECT_NEAR(4.0, observed_speed, 0.001);
}

TEST(CyclonePatch, ContactPointRotationIsIncluded)
{
  cyclone::RigidBody body;
  PrepareBody(body, cyclone::Vector3(0.0, 0.0, 0.0));
  body.setRotation(0.0, 0.0, 2.0);
  cyclone::Contact contact = MakeContact(&body, cyclone::Vector3(0, 1, 0));
  cyclone::ContactResolver resolver(10);
  double observed_speed = 0.0;
  resolver.setObserver(
      [&observed_speed](const cyclone::Contact* _contacts, unsigned _count) {
        observed_speed = _contacts[0].getClosingSpeed();
      });

  resolver.resolveContacts(&contact, 1, kFixedStep);

  EXPECT_NEAR(2.0, observed_speed, 0.01);
}

TEST(CyclonePatch, ObserverRunsBeforeResolution)
{
  cyclone::RigidBody body;
  PrepareBody(body, cyclone::Vector3(0.0, 0.0, 0.0));
  body.setVelocity(-4.0, 0.0, 0.0);
  cyclone::Contact contact = MakeContact(&body, cyclone::Vector3(0, 0, 0));
  cyclone::ContactResolver resolver(10);
  int calls = 0;
  double observed_speed = 0.0;
  double body_speed_during_call = 0.0;
  resolver.setObserver([&](const cyclone::Contact* _contacts,
                           unsigned _count) {
    ++calls;
    observed_speed = _contacts[0].getClosingSpeed();
    body_speed_during_call = body.getVelocity().x;
  });

  resolver.resolveContacts(&contact, 1, kFixedStep);
  int calls_after_first = calls;
  resolver.resolveContacts(&contact, 0, kFixedStep);

  EXPECT_EQ(1, calls_after_first);
  EXPECT_EQ(1, calls);
  EXPECT_NEAR(4.0, observed_speed, 0.001);
  EXPECT_NEAR(-4.0, body_speed_during_call, 0.001);
  EXPECT_GT(body.getVelocity().x, -4.0);
}

TEST(CollisionEvent, RestingStackIsSilent)
{
  CollisionEventGenerator generator;
  std::vector<ContactSnapshot> quiet = {
      MakeSnapshot(kIdA, kWorldGroundId, 0.05),
      MakeSnapshot(kIdA, kIdB, 0.05),
      MakeSnapshot(kIdB, kIdC, 0.05),
      MakeSnapshot(kIdC, kWorldGroundId, 0.05)};
  int event_count = 0;

  for (int step = 1; step <= 600; ++step)
  {
    event_count += static_cast<int>(generator.Generate(quiet, true, step)
                                        .size());
  }

  EXPECT_EQ(0, event_count);
}

TEST(CollisionEvent, SubthresholdContactNeverExits)
{
  CollisionEventGenerator generator;
  std::vector<std::vector<ContactSnapshot>> steps = {
      Pair(0.99), Pair(0.99), Pair(0.99), NoContact(), NoContact()};
  int event_count = 0;

  for (int step = 0; step < 5; ++step)
  {
    event_count += static_cast<int>(
        generator.Generate(steps[step], true, step + 1).size());
  }

  EXPECT_EQ(0, event_count);
}

TEST(CollisionEvent, ReimpactWhileStillTouching)
{
  CollisionEventGenerator generator;
  std::vector<std::vector<ContactSnapshot>> steps = {
      Pair(4.0),  Pair(0.05), Pair(0.05),  Pair(0.05),
      Pair(0.05), Pair(5.0),  NoContact(), NoContact()};
  std::vector<CollisionEvent> all_events;

  for (int step = 0; step < 8; ++step)
  {
    for (const CollisionEvent& event :
         generator.Generate(steps[step], true, step + 1))
    {
      all_events.push_back(event);
    }
  }

  ASSERT_EQ(4, static_cast<int>(all_events.size()));
  EXPECT_EQ(1, all_events[0].step);
  EXPECT_EQ(4, all_events[1].step);
  EXPECT_EQ(6, all_events[2].step);
  EXPECT_EQ(8, all_events[3].step);
  EXPECT_EQ(CollisionEventType::kEnter, all_events[2].type);
  EXPECT_EQ(CollisionEventType::kExit, all_events[3].type);
}

TEST(CollisionEvent, OneMissingStepDoesNotExit)
{
  CollisionEventGenerator generator;
  std::vector<std::vector<ContactSnapshot>> steps = {
      Pair(4.0), NoContact(), Pair(0.05), NoContact(), NoContact()};
  std::vector<CollisionEvent> all_events;

  for (int step = 0; step < 5; ++step)
  {
    for (const CollisionEvent& event :
         generator.Generate(steps[step], true, step + 1))
    {
      all_events.push_back(event);
    }
  }

  ASSERT_EQ(2, static_cast<int>(all_events.size()));
  EXPECT_EQ(CollisionEventType::kEnter, all_events[0].type);
  EXPECT_EQ(1, all_events[0].step);
  EXPECT_EQ(CollisionEventType::kExit, all_events[1].type);
  EXPECT_EQ(5, all_events[1].step);
}

TEST(CollisionEvent, IndependentPairs)
{
  CollisionEventGenerator generator;
  std::vector<ContactSnapshot> snapshots = {
      MakeSnapshot(kIdA, kIdB, 4.0),
      MakeSnapshot(kIdB, kWorldGroundId, 0.1),
      MakeSnapshot(kIdA, kIdC, 2.0)};

  std::vector<CollisionEvent> events = generator.Generate(snapshots, true, 1);

  ASSERT_EQ(2, static_cast<int>(events.size()));
  EXPECT_EQ(kIdB, events[0].second_id);
  EXPECT_EQ(kIdC, events[1].second_id);
}

TEST(CollisionEvent, RealRestingTowerDoesNotSpam)
{
  SceneObjects scene;
  PhysicsWorld world;
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0.0, 1.0, 0.0);
  ground.offset = 0.0;
  world.RegisterPlane(ground);
  LevelBuilder().BuildPillarCube(scene, world);
  scene.ForEach([](GameEntity& _entity) {
    _entity.GetBody().setCanSleep(false);
  });

  for (int step = 0; step < 180; ++step)
  {
    world.Step(kFixedStep);
  }
  world.ResetEvents();

  int event_count = 0;
  int contact_count = 0;
  for (int step = 0; step < 600; ++step)
  {
    world.Step(kFixedStep);
    event_count += static_cast<int>(world.GetLastEvents().size());
    contact_count += world.GetLastContactCount();
  }

  EXPECT_EQ(0, event_count);
  EXPECT_GT(contact_count, 0);
}

TEST(CollisionEvent, IncompleteStepDoesNotCauseFalseExit)
{
  CollisionEventGenerator generator;
  int exit_count = 0;

  std::vector<CollisionEvent> first = generator.Generate(Pair(4.0), true, 1);
  for (int step = 2; step <= 3; ++step)
  {
    exit_count += static_cast<int>(
        generator.Generate(NoContact(), false, step).size());
  }
  exit_count += static_cast<int>(generator.Generate(Pair(0.05), true, 4)
                                     .size());

  ASSERT_EQ(1, static_cast<int>(first.size()));
  EXPECT_EQ(CollisionEventType::kEnter, first[0].type);
  EXPECT_EQ(0, exit_count);
}

}
