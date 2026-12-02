#ifndef SIEGELAB_LIBRARY_SCENE_OBJECTS_H_
#define SIEGELAB_LIBRARY_SCENE_OBJECTS_H_

#include <concepts>
#include <functional>
#include <type_traits>

#include "Launcher.h"
#include "game_entity.h"
#include "object_pool.h"

namespace siege_lab
{

constexpr int kMaxEntities = 64;

class SceneObjects
{
 public:
  SceneObjects() = default;
  SceneObjects(const SceneObjects&) = delete;
  SceneObjects& operator=(const SceneObjects&) = delete;
  ~SceneObjects();

  template <typename EntityType>
    requires std::derived_from<EntityType, GameEntity> && (!std::is_abstract_v<EntityType>)
  EntityId CreateEntity()
  {
    EntityType* entity = new EntityType();
    entity->ConfigurePhysics();
    return AddEntity(entity);
  }

  EntityId SpawnProjectile(const ShotSettings& _settings);
  GameEntity* Get(EntityId _id);
  bool Destroy(EntityId _id);
  void Clear();
  void ForEach(const std::function<void(GameEntity&)>& _function);
  int GetLiveCount() const { return m_pool.GetLiveCount(); }

 private:
  EntityId    AddEntity(GameEntity* _entity);

  ObjectPool<GameEntity*, kMaxEntities> m_pool;
};

}  

#endif  
