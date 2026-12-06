#include "pch.h"

#include "physics_world.h"

namespace siege_lab
{

constexpr int    kResolverIterations = 100;
constexpr double kFriction = 0.5;
constexpr double kRestitution = 0.0;
constexpr double kContactTolerance = 0.1;
constexpr double kTimeEpsilon = 1e-9;

PhysicsWorld::PhysicsWorld(int _max_contacts)
    : m_resolver(kResolverIterations)
{
  m_max_contacts = _max_contacts;
  m_contacts.resize(_max_contacts);
  m_data.contactArray = m_contacts.data();
  m_data.friction = kFriction;
  m_data.restitution = kRestitution;
  m_data.tolerance = kContactTolerance;
  m_data.reset(m_max_contacts);
  m_resolver.setIterations(kResolverIterations, kResolverIterations);
  m_resolver.setObserver(
      [this](const cyclone::Contact* _contacts, unsigned _count) {
        CopySnapshots(_contacts, _count);
      });
}

void PhysicsWorld::RegisterSphere(EntityId _id, cyclone::RigidBody& _body,
                                  cyclone::CollisionSphere& _sphere)
{
  PhysicsRegistration registration;
  registration.id = _id;
  registration.body = &_body;
  registration.sphere = &_sphere;
  m_registrations.push_back(registration);
}

void PhysicsWorld::RegisterBox(EntityId _id, cyclone::RigidBody& _body,
                               cyclone::CollisionBox& _box)
{
  PhysicsRegistration registration;
  registration.id = _id;
  registration.body = &_body;
  registration.box = &_box;
  m_registrations.push_back(registration);
}

void PhysicsWorld::RegisterPlane(const cyclone::CollisionPlane& _plane)
{
  m_planes.push_back(_plane);
}

void PhysicsWorld::UnregisterObject(EntityId _id)
{
  std::erase_if(m_registrations,
                [_id](const PhysicsRegistration& _registration) {
                  return _registration.id == _id;
                });
  m_generator.RemoveEntity(_id);
}

void PhysicsWorld::Step(double _dt)
{
  m_snapshots.clear();
  m_coverage_complete = true;

  IntegrateBodies(_dt);
  UpdateColliders();
  m_data.reset(m_max_contacts);
  DetectContacts();
  m_last_contact_count = static_cast<int>(m_data.contactCount);

  m_resolver.resolveContacts(m_data.contactArray, m_data.contactCount, _dt);
  for (PhysicsRegistration& registration : m_registrations)
  {
    registration.body->calculateDerivedData();
  }
  UpdateColliders();

  m_last_events =
      m_generator.Generate(m_snapshots, m_coverage_complete, m_step_index);
  m_dispatcher.Publish(m_last_events);
  ++m_step_index;
}

void PhysicsWorld::Reset()
{
  m_registrations.clear();
  m_planes.clear();
  m_snapshots.clear();
  m_last_events.clear();
  m_generator.Reset();
  m_last_contact_count = 0;
  m_step_index = 0;
  m_accumulator = 0.0;
}

void PhysicsWorld::ResetEvents()
{
  m_generator.Reset();
  m_last_events.clear();
}

int PhysicsWorld::ConsumeFixedSteps(double _frame_time)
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

int PhysicsWorld::GetRegistrationCount() const
{
  return static_cast<int>(m_registrations.size());
}

const std::vector<ContactSnapshot>& PhysicsWorld::GetLastSnapshots() const
{
  return m_snapshots;
}

const std::vector<CollisionEvent>& PhysicsWorld::GetLastEvents() const
{
  return m_last_events;
}

CollisionEventDispatcher& PhysicsWorld::GetDispatcher()
{
  return m_dispatcher;
}

bool PhysicsWorld::IsDynamic(const PhysicsRegistration& _registration) const
{
  return _registration.body->getInverseMass() > 0.0;
}

bool PhysicsWorld::HasRoom()
{
  if (m_data.contactsLeft <= 0)
  {
    m_coverage_complete = false;
    return false;
  }
  return true;
}

void PhysicsWorld::IntegrateBodies(double _dt)
{
  for (PhysicsRegistration& registration : m_registrations)
  {
    if (IsDynamic(registration))
    {
      registration.body->integrate(_dt);
    }
  }
}

void PhysicsWorld::UpdateColliders()
{
  for (PhysicsRegistration& registration : m_registrations)
  {
    if (registration.sphere != nullptr)
    {
      registration.sphere->calculateInternals();
    }
    if (registration.box != nullptr)
    {
      registration.box->calculateInternals();
    }
  }
}

void PhysicsWorld::DetectContacts()
{
  for (size_t first = 0; first < m_registrations.size(); ++first)
  {
    for (size_t second = first + 1; second < m_registrations.size(); ++second)
    {
      DetectPair(m_registrations[first], m_registrations[second]);
    }
    DetectWithPlanes(m_registrations[first]);
  }
}

void PhysicsWorld::DetectPair(const PhysicsRegistration& _a,
                              const PhysicsRegistration& _b)
{
  if (!IsDynamic(_a) && !IsDynamic(_b))
  {
    return;
  }
  if (!HasRoom())
  {
    return;
  }

  if (_a.sphere != nullptr && _b.sphere != nullptr)
  {
    cyclone::CollisionDetector::sphereAndSphere(*_a.sphere, *_b.sphere,
                                                &m_data);
  }
  else if (_a.box != nullptr && _b.sphere != nullptr)
  {
    cyclone::CollisionDetector::boxAndSphere(*_a.box, *_b.sphere, &m_data);
  }
  else if (_a.sphere != nullptr && _b.box != nullptr)
  {
    cyclone::CollisionDetector::boxAndSphere(*_b.box, *_a.sphere, &m_data);
  }
  else
  {
    cyclone::CollisionDetector::boxAndBox(*_a.box, *_b.box, &m_data);
  }
}

void PhysicsWorld::DetectWithPlanes(const PhysicsRegistration& _registration)
{
  if (!IsDynamic(_registration))
  {
    return;
  }
  for (const cyclone::CollisionPlane& plane : m_planes)
  {
    if (!HasRoom())
    {
      return;
    }
    if (_registration.sphere != nullptr)
    {
      cyclone::CollisionDetector::sphereAndHalfSpace(*_registration.sphere,
                                                     plane, &m_data);
    }
    else
    {
      cyclone::CollisionDetector::boxAndHalfSpace(*_registration.box, plane,
                                                  &m_data);
    }
  }
}

void PhysicsWorld::CopySnapshots(const cyclone::Contact* _contacts,
                                 unsigned _count)
{
  for (unsigned index = 0; index < _count; ++index)
  {
    const cyclone::Contact& contact = _contacts[index];
    ContactSnapshot snapshot;
    snapshot.first_id = FindId(contact.body[0]);
    snapshot.second_id = kWorldGroundId;
    if (contact.body[1] != nullptr)
    {
      snapshot.second_id = FindId(contact.body[1]);
    }
    snapshot.point = contact.contactPoint;
    snapshot.normal = contact.contactNormal;
    snapshot.closing_speed = contact.getClosingSpeed();
    m_snapshots.push_back(snapshot);
  }
}

EntityId PhysicsWorld::FindId(const cyclone::RigidBody* _body) const
{
  for (const PhysicsRegistration& registration : m_registrations)
  {
    if (registration.body == _body)
    {
      return registration.id;
    }
  }
  return EntityId{};
}

}
