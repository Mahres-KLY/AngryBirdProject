#ifndef SIEGELAB_LIBRARY_TEMPORARY_PHYSICS_H_
#define SIEGELAB_LIBRARY_TEMPORARY_PHYSICS_H_

#include <array>

#include <cyclone/collide_fine.h>
#include <cyclone/contacts.h>

#include "projectile.h"

namespace siege_lab
{

constexpr double kFixedStep = 1.0 / 60.0;
constexpr int    kMaxContacts = 4;

class TemporaryPhysics
{
 public:
  TemporaryPhysics();
  int  ConsumeFixedSteps(double _frame_time);
  void Step(Projectile& _projectile);
  int  GetTotalContacts() const { return m_total_contacts; }

 private:
  std::array<cyclone::Contact, kMaxContacts> m_contacts;
  cyclone::CollisionPlane                    m_ground;
  cyclone::CollisionData                     m_collision_data;
  cyclone::ContactResolver                   m_resolver;
  double                                     m_accumulator = 0.0;
  int                                        m_total_contacts = 0;
};

}  // namespace siege_lab

#endif  // SIEGELAB_LIBRARY_TEMPORARY_PHYSICS_H_
