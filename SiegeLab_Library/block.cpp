#include "pch.h"

#include "block.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <rlgl.h>

#include "trajectory_predictor.h"

namespace siege_lab
{

constexpr double kBlockGravity = -9.81;
constexpr double kBlockLinearDamping = 0.98;
constexpr double kBlockAngularDamping = 0.85;
constexpr double kRadiansToDegrees = 180.0 / 3.14159265358979;

Block::Block()
{
  m_box.body = &GetBody();
}

void Block::Draw() const
{
  cyclone::Vector3 position = GetBody().getPosition();
  cyclone::Quaternion orientation = GetBody().getOrientation();

  double cos_half_angle = std::clamp(orientation.r, -1.0, 1.0);
  double sin_half_angle = std::sqrt(1.0 - cos_half_angle * cos_half_angle);
  double angle = 2.0 * std::acos(cos_half_angle) * kRadiansToDegrees;
  cyclone::Vector3 axis(1.0, 0.0, 0.0);
  if (sin_half_angle > 0.001)
  {
    axis = cyclone::Vector3(orientation.i, orientation.j, orientation.k);
    axis *= 1.0 / sin_half_angle;
  }

  ::Vector3 size = {static_cast<float>(m_box.halfSize.x * 2.0),
                    static_cast<float>(m_box.halfSize.y * 2.0),
                    static_cast<float>(m_box.halfSize.z * 2.0)};

  rlPushMatrix();
  rlTranslatef(static_cast<float>(position.x), static_cast<float>(position.y),
               static_cast<float>(position.z));
  rlRotatef(static_cast<float>(angle), static_cast<float>(axis.x),
            static_cast<float>(axis.y), static_cast<float>(axis.z));
  DrawCubeV(::Vector3{0.0f, 0.0f, 0.0f}, size, BEIGE);
  DrawCubeWiresV(::Vector3{0.0f, 0.0f, 0.0f}, size, BROWN);
  rlPopMatrix();
}

void Block::RegisterPhysics(PhysicsWorld& _world, EntityId _id)
{
  _world.RegisterBox(_id, GetBody(), m_box);
}

void Block::AddToPrediction(TrajectoryPredictor& _predictor) const
{
  _predictor.AddBox(GetBody().getPosition(), m_box.halfSize);
}

void Block::SetupBox(double _mass, const cyclone::Vector3& _half_size,
                     const cyclone::Vector3& _position)
{
  cyclone::RigidBody& body = GetBody();
  cyclone::Matrix3 inertia_tensor;
  inertia_tensor.setBlockInertiaTensor(_half_size, _mass);

  m_box.halfSize = _half_size;
  body.setPosition(_position);
  body.setMass(_mass);
  body.setInertiaTensor(inertia_tensor);
  body.setDamping(kBlockLinearDamping, kBlockAngularDamping);
  body.setAcceleration(cyclone::Vector3(0.0, kBlockGravity, 0.0));
  body.setAwake(true);
  body.setCanSleep(true);
  body.calculateDerivedData();
  m_box.calculateInternals();
}

void Block::SetupFixedBox(const cyclone::Vector3& _half_size,
                          const cyclone::Vector3& _position)
{
  cyclone::RigidBody& body = GetBody();

  m_box.halfSize = _half_size;
  body.setPosition(_position);
  body.setInverseMass(0.0);
  body.setInverseInertiaTensor(cyclone::Matrix3());
  body.setDamping(1.0, 1.0);
  body.setAcceleration(cyclone::Vector3(0.0, 0.0, 0.0));
  body.setAwake(true);
  body.setCanSleep(false);
  body.calculateDerivedData();
  m_box.calculateInternals();
}

void PillarBlock::ConfigurePhysics()
{
  SetupBox(3.0, cyclone::Vector3(0.5, 1.5, 0.5),
           cyclone::Vector3(0.0, 1.5, 0.0));
}

void CubeBlock::ConfigurePhysics()
{
  SetupBox(1.5, cyclone::Vector3(0.5, 0.5, 0.5),
           cyclone::Vector3(0.0, 3.5, 0.0));
}

void CageBlock::ConfigurePhysics()
{
  SetupFixedBox(cyclone::Vector3(0.35, 0.65, 0.5),
                cyclone::Vector3(3.6, 0.65, 0.0));
}

}
