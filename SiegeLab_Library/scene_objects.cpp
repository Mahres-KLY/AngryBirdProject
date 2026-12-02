#include "pch.h"

#include "scene_objects.h"

namespace siege_lab
{

    SceneObjects::~SceneObjects()
    {
        Clear();
    }

    Projectile* SceneObjects::SpawnProjectile(const ShotSettings& _settings)
    {
        Projectile* projectile = nullptr;
        if (_settings.projectile_kind == ProjectileKind::kHeavy)
        {
            projectile = new HeavyProjectile();
        }
        else
        {
            projectile = new StandardProjectile();
        }
        projectile->ConfigurePhysics();
        projectile->Fire(_settings);
        m_pool.Create(projectile);
        return projectile;
    }

    GameEntity* SceneObjects::Get(EntityId _id)
    {
        GameEntity** stored_pointer = m_pool.Get(_id);
        if (stored_pointer == nullptr)
        {
            return nullptr;
        }
        return *stored_pointer;
    }

    bool SceneObjects::Destroy(EntityId _id)
    {
        GameEntity* entity = Get(_id);
        if (entity == nullptr)
        {
            return false;
        }
        delete entity;
        return m_pool.Destroy(_id);
    }

    void SceneObjects::Clear()
    {
        m_pool.ForEach([](GameEntity*& _entity) { delete _entity; });
        m_pool.Clear();
    }

    void SceneObjects::ForEach(
        const std::function<void(GameEntity&)>& _function)
    {
        m_pool.ForEach([&_function](GameEntity*& _entity) { _function(*_entity); });
    }

}