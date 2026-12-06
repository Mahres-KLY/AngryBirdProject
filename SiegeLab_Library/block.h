#ifndef SIEGELAB_LIBRARY_BLOCK_H_
#define SIEGELAB_LIBRARY_BLOCK_H_

#include <cyclone/collide_fine.h>

#include "game_entity.h"

namespace siege_lab
{

class Block : public GameEntity
{
 public:
  Block();
  void                         Draw() const override;
  void                         RegisterPhysics(PhysicsWorld& _world,
                                               EntityId _id) override;
  void                         AddToPrediction(
      TrajectoryPredictor& _predictor) const override;
  cyclone::CollisionBox&       GetBox() { return m_box; }
  const cyclone::CollisionBox& GetBox() const { return m_box; }

 protected:
  void                         SetupBox(double _mass,
                                        const cyclone::Vector3& _half_size,
                                        const cyclone::Vector3& _position);
  void                         SetupFixedBox(
      const cyclone::Vector3& _half_size, const cyclone::Vector3& _position);

 private:
  cyclone::CollisionBox        m_box;
};

class PillarBlock : public Block
{
 public:
  void ConfigurePhysics() override;
};

class CubeBlock : public Block
{
 public:
  void ConfigurePhysics() override;
};

class CageBlock : public Block
{
 public:
  void ConfigurePhysics() override;
};

}

#endif
