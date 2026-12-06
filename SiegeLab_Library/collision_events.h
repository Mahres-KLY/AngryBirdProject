#ifndef SIEGELAB_LIBRARY_COLLISION_EVENTS_H_
#define SIEGELAB_LIBRARY_COLLISION_EVENTS_H_

#include <vector>

#include <cyclone/core.h>

#include "object_pool.h"

namespace siege_lab
{

constexpr EntityId kWorldGroundId = {-2, 0};
constexpr double   kEnterSpeed = 1.0;
constexpr double   kQuietSpeed = 0.2;
constexpr int      kQuietStepsForExit = 3;
constexpr int      kMissingStepsForExit = 2;

enum class CollisionEventType
{
  kEnter,
  kExit,
};

struct ContactSnapshot
{
  EntityId         first_id;
  EntityId         second_id;
  cyclone::Vector3 point;
  cyclone::Vector3 normal;
  double           closing_speed = 0.0;
};

struct CollisionEvent
{
  CollisionEventType type = CollisionEventType::kEnter;
  EntityId           first_id;
  EntityId           second_id;
  cyclone::Vector3   point;
  cyclone::Vector3   normal;
  double             impact_speed = 0.0;
  int                step = 0;
};

struct CollisionPairState
{
  EntityId first_id;
  EntityId second_id;
  bool     armed = true;
  int      quiet_steps = 0;
  int      missing_steps = 0;
  bool     seen_this_step = false;
};

class CollisionEventGenerator
{
 public:
  std::vector<CollisionEvent> Generate(
      const std::vector<ContactSnapshot>& _snapshots,
      bool _coverage_complete, int _step);
  void                        Reset();
  void                        RemoveEntity(EntityId _id);

 private:
  std::vector<ContactSnapshot> KeepFastestPerPair(
      const std::vector<ContactSnapshot>& _snapshots) const;
  CollisionPairState&          FindOrAddState(EntityId _first_id,
                                              EntityId _second_id);
  void                         UpdatePresentPair(
      const ContactSnapshot& _pair, int _step);
  void                         UpdateMissingPairs(int _step);
  void                         AddEvent(CollisionEventType _type,
                                        const ContactSnapshot& _pair,
                                        int _step);

  std::vector<CollisionPairState> m_states;
  std::vector<CollisionEvent>     m_events;
};

class ICollisionListener
{
 public:
  virtual ~ICollisionListener() = default;
  virtual void OnCollision(const CollisionEvent& _event) = 0;
};

struct ListenerSlot
{
  int                 token = 0;
  ICollisionListener* listener = nullptr;
};

class CollisionEventDispatcher
{
 public:
  int  Subscribe(ICollisionListener* _listener);
  void Unsubscribe(int _token);
  void Publish(const std::vector<CollisionEvent>& _events);
  void Clear();
  int  GetListenerCount() const;

 private:
  std::vector<ListenerSlot> m_slots;
  int                       m_next_token = 1;
};

}

#endif
