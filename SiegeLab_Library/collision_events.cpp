#include "pch.h"

#include "collision_events.h"

namespace siege_lab
{

bool IsBefore(EntityId _a, EntityId _b)
{
  if (_a.slot != _b.slot)
  {
    return _a.slot < _b.slot;
  }
  return _a.generation < _b.generation;
}

ContactSnapshot MakeCanonical(const ContactSnapshot& _snapshot)
{
  ContactSnapshot result = _snapshot;
  if (IsBefore(_snapshot.second_id, _snapshot.first_id))
  {
    result.first_id = _snapshot.second_id;
    result.second_id = _snapshot.first_id;
    result.normal = _snapshot.normal * -1.0;
  }
  return result;
}

std::vector<CollisionEvent> CollisionEventGenerator::Generate(
    const std::vector<ContactSnapshot>& _snapshots, bool _coverage_complete,
    int _step)
{
  m_events.clear();
  for (CollisionPairState& state : m_states)
  {
    state.seen_this_step = false;
  }

  std::vector<ContactSnapshot> pairs = KeepFastestPerPair(_snapshots);
  for (const ContactSnapshot& pair : pairs)
  {
    UpdatePresentPair(pair, _step);
  }

  if (_coverage_complete)
  {
    UpdateMissingPairs(_step);
  }
  return m_events;
}

void CollisionEventGenerator::Reset()
{
  m_states.clear();
  m_events.clear();
}

void CollisionEventGenerator::RemoveEntity(EntityId _id)
{
  std::erase_if(m_states, [_id](const CollisionPairState& _state) {
    return _state.first_id == _id || _state.second_id == _id;
  });
}

std::vector<ContactSnapshot> CollisionEventGenerator::KeepFastestPerPair(
    const std::vector<ContactSnapshot>& _snapshots) const
{
  std::vector<ContactSnapshot> pairs;
  for (const ContactSnapshot& snapshot : _snapshots)
  {
    ContactSnapshot canonical = MakeCanonical(snapshot);
    bool found = false;
    for (ContactSnapshot& pair : pairs)
    {
      if (pair.first_id == canonical.first_id &&
          pair.second_id == canonical.second_id)
      {
        found = true;
        if (canonical.closing_speed > pair.closing_speed)
        {
          pair = canonical;
        }
      }
    }
    if (!found)
    {
      pairs.push_back(canonical);
    }
  }
  return pairs;
}

CollisionPairState& CollisionEventGenerator::FindOrAddState(
    EntityId _first_id, EntityId _second_id)
{
  for (CollisionPairState& state : m_states)
  {
    if (state.first_id == _first_id && state.second_id == _second_id)
    {
      return state;
    }
  }
  CollisionPairState new_state;
  new_state.first_id = _first_id;
  new_state.second_id = _second_id;
  m_states.push_back(new_state);
  return m_states.back();
}

void CollisionEventGenerator::UpdatePresentPair(const ContactSnapshot& _pair,
                                                int _step)
{
  CollisionPairState& state = FindOrAddState(_pair.first_id, _pair.second_id);
  state.seen_this_step = true;
  state.missing_steps = 0;

  if (state.armed)
  {
    if (_pair.closing_speed >= kEnterSpeed)
    {
      AddEvent(CollisionEventType::kEnter, _pair, _step);
      state.armed = false;
      state.quiet_steps = 0;
    }
    return;
  }

  if (_pair.closing_speed <= kQuietSpeed)
  {
    ++state.quiet_steps;
  }
  else
  {
    state.quiet_steps = 0;
  }

  if (state.quiet_steps >= kQuietStepsForExit)
  {
    AddEvent(CollisionEventType::kExit, _pair, _step);
    state.armed = true;
    state.quiet_steps = 0;
  }
}

void CollisionEventGenerator::UpdateMissingPairs(int _step)
{
  for (CollisionPairState& state : m_states)
  {
    if (state.armed || state.seen_this_step)
    {
      continue;
    }
    ++state.missing_steps;
    if (state.missing_steps >= kMissingStepsForExit)
    {
      ContactSnapshot pair;
      pair.first_id = state.first_id;
      pair.second_id = state.second_id;
      AddEvent(CollisionEventType::kExit, pair, _step);
      state.armed = true;
      state.quiet_steps = 0;
      state.missing_steps = 0;
    }
  }
}

void CollisionEventGenerator::AddEvent(CollisionEventType _type,
                                       const ContactSnapshot& _pair,
                                       int _step)
{
  CollisionEvent event;
  event.type = _type;
  event.first_id = _pair.first_id;
  event.second_id = _pair.second_id;
  event.point = _pair.point;
  event.normal = _pair.normal;
  event.impact_speed = _pair.closing_speed;
  event.step = _step;
  m_events.push_back(event);
}

int CollisionEventDispatcher::Subscribe(ICollisionListener* _listener)
{
  ListenerSlot slot;
  slot.token = m_next_token;
  slot.listener = _listener;
  m_slots.push_back(slot);
  ++m_next_token;
  return slot.token;
}

void CollisionEventDispatcher::Unsubscribe(int _token)
{
  for (ListenerSlot& slot : m_slots)
  {
    if (slot.token == _token)
    {
      slot.listener = nullptr;
    }
  }
}

void CollisionEventDispatcher::Publish(
    const std::vector<CollisionEvent>& _events)
{
  for (const CollisionEvent& event : _events)
  {
    for (size_t index = 0; index < m_slots.size(); ++index)
    {
      if (m_slots[index].listener != nullptr)
      {
        m_slots[index].listener->OnCollision(event);
      }
    }
  }
  std::erase_if(m_slots, [](const ListenerSlot& _slot) {
    return _slot.listener == nullptr;
  });
}

void CollisionEventDispatcher::Clear()
{
  m_slots.clear();
}

int CollisionEventDispatcher::GetListenerCount() const
{
  int count = 0;
  for (const ListenerSlot& slot : m_slots)
  {
    if (slot.listener != nullptr)
    {
      ++count;
    }
  }
  return count;
}

}
