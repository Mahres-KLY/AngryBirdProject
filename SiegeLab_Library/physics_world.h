#ifndef SIEGELAB_LIBRARY_PHYSICS_WORLD_H_
#define SIEGELAB_LIBRARY_PHYSICS_WORLD_H_

#include <vector>

#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

#include "collision_events.h"
#include "object_pool.h"

namespace siege_lab
{

constexpr double kFixedStep = 1.0 / 60.0;
constexpr int    kDefaultMaxContacts = 256;

struct PhysicsRegistration
{
  EntityId                  id;
  cyclone::RigidBody*       body = nullptr;
  cyclone::CollisionSphere* sphere = nullptr;
  cyclone::CollisionBox*    box = nullptr;
};

class PhysicsWorld
{
 public:
  PhysicsWorld(int _max_contacts = kDefaultMaxContacts);

  void RegisterSphere(EntityId _id, cyclone::RigidBody& _body,
                      cyclone::CollisionSphere& _sphere);
  void RegisterBox(EntityId _id, cyclone::RigidBody& _body,
                   cyclone::CollisionBox& _box);
  void RegisterPlane(const cyclone::CollisionPlane& _plane);
  void UnregisterObject(EntityId _id);
  void Step(double _dt);
  void Reset();
  void ResetEvents();
  int  ConsumeFixedSteps(double _frame_time);

  int  GetRegistrationCount() const;
  int  GetLastContactCount() const { return m_last_contact_count; }
  bool IsCoverageComplete() const { return m_coverage_complete; }
  const std::vector<ContactSnapshot>& GetLastSnapshots() const;
  const std::vector<CollisionEvent>&  GetLastEvents() const;
  CollisionEventDispatcher&           GetDispatcher();

 private:
  bool     IsDynamic(const PhysicsRegistration& _registration) const;
  bool     HasRoom();
  void     IntegrateBodies(double _dt);
  void     UpdateColliders();
  void     DetectContacts();
  void     DetectPair(const PhysicsRegistration& _a,
                      const PhysicsRegistration& _b);
  void     DetectWithPlanes(const PhysicsRegistration& _registration);
  void     CopySnapshots(const cyclone::Contact* _contacts, unsigned _count);
  EntityId FindId(const cyclone::RigidBody* _body) const;

  std::vector<PhysicsRegistration>     m_registrations;
  std::vector<cyclone::CollisionPlane> m_planes;
  std::vector<cyclone::Contact>        m_contacts;
  cyclone::CollisionData               m_data;
  cyclone::ContactResolver             m_resolver;
  std::vector<ContactSnapshot>         m_snapshots;
  std::vector<CollisionEvent>          m_last_events;
  CollisionEventGenerator              m_generator;
  CollisionEventDispatcher             m_dispatcher;
  int                                  m_max_contacts = 0;
  int                                  m_last_contact_count = 0;
  bool                                 m_coverage_complete = true;
  int                                  m_step_index = 0;
  double                               m_accumulator = 0.0;
};

}

#endif
