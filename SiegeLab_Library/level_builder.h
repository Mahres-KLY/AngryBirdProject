#ifndef SIEGELAB_LIBRARY_LEVEL_BUILDER_H_
#define SIEGELAB_LIBRARY_LEVEL_BUILDER_H_

#include "object_pool.h"
#include "physics_world.h"
#include "scene_objects.h"

namespace siege_lab
{

struct Tower
{
  EntityId pillar_id;
  EntityId cube_id;
};

class LevelBuilder
{
 public:
  Tower BuildPillarCube(SceneObjects& _scene, PhysicsWorld& _world) const;
};

}

#endif
