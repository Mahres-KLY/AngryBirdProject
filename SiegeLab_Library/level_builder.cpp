#include "pch.h"

#include "level_builder.h"

#include "block.h"

namespace siege_lab
{

Tower LevelBuilder::BuildPillarCube(SceneObjects& _scene,
                                    PhysicsWorld& _world) const
{
  Tower tower;
  tower.pillar_id = _scene.CreateEntity<PillarBlock>();
  tower.cube_id = _scene.CreateEntity<CubeBlock>();

  _scene.Get(tower.pillar_id)->RegisterPhysics(_world, tower.pillar_id);
  _scene.Get(tower.cube_id)->RegisterPhysics(_world, tower.cube_id);
  return tower;
}

}
