#ifndef SIEGELAB_LIBRARY_PROJECTILE_H_
#define SIEGELAB_LIBRARY_PROJECTILE_H_

#include <cyclone/collide_fine.h>

#include "Launcher.h"
#include "game_entity.h"

namespace siege_lab
{

class Projectile : public GameEntity
{
 public:
  Projectile();
  void Fire(const ShotSettings& _settings);
  void Draw() const override;
  void RegisterPhysics(PhysicsWorld& _world, EntityId _id) override;
  cyclone::CollisionSphere& GetSphere() { return m_sphere; }
  const cyclone::CollisionSphere& GetSphere() const { return m_sphere; }

 protected:
  void SetupSphere(double _mass, double _radius);

 private:
  cyclone::CollisionSphere m_sphere;
};

class StandardProjectile : public Projectile
{
 public:
  void ConfigurePhysics() override;
};

class HeavyProjectile : public Projectile
{
 public:
  void ConfigurePhysics() override;
};

}  

#endif  
