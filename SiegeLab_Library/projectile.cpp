#include "pch.h"

#include "projectile.h"

#include <raylib.h>

namespace siege_lab
{

constexpr double kGravity = -9.81;
constexpr double kLinearDamping = 0.99;
constexpr double kAngularDamping = 0.8;

Projectile::Projectile()
{
  m_sphere.body = &GetBody();
  m_sphere.radius = 0.0;
}

void Projectile::Fire(const ShotSettings& _settings)
{
  cyclone::RigidBody& body = GetBody();
  body.setPosition(_settings.origin);
  body.setVelocity(_settings.direction * _settings.speed);
  body.setAwake(true);
  body.calculateDerivedData();
  m_sphere.calculateInternals();
}

void Projectile::Draw() const
{
  cyclone::Vector3 position = GetBody().getPosition();
  ::Vector3 center = {static_cast<float>(position.x),
                      static_cast<float>(position.y),
                      static_cast<float>(position.z)};
  DrawSphere(center, static_cast<float>(m_sphere.radius), RED);
}

void Projectile::RegisterPhysics(PhysicsWorld& _world, EntityId _id)
{
  _world.RegisterSphere(_id, GetBody(), m_sphere);
}

void Projectile::SetupSphere(double _mass, double _radius)
{
  cyclone::RigidBody& body = GetBody();
  double inertia = 0.4 * _mass * _radius * _radius;
  cyclone::Matrix3 inertia_tensor;
  inertia_tensor.setInertiaTensorCoeffs(inertia, inertia, inertia);

  m_sphere.radius = _radius;
  body.setMass(_mass);
  body.setInertiaTensor(inertia_tensor);
  body.setDamping(kLinearDamping, kAngularDamping);
  body.setAcceleration(cyclone::Vector3(0.0, kGravity, 0.0));
  body.setAwake(true);
  body.setCanSleep(true);
  body.calculateDerivedData();
  m_sphere.calculateInternals();
}

void StandardProjectile::ConfigurePhysics()
{
  SetupSphere(1.0, 0.28);
}

void HeavyProjectile::ConfigurePhysics()
{
  SetupSphere(2.0, 0.36);
}

} 
