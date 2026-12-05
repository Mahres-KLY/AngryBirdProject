#include "pch.h"

#include "projectile.h"
#include "scene_objects.h"

namespace siege_lab
{

	class TestEntity : public GameEntity
	{
	public:
		void ConfigurePhysics() override {}
		void Draw() const override { ++m_draw_count; }
		int  GetDrawCount() const { return m_draw_count; }

	private:
		mutable int m_draw_count = 0;
	};

	template <typename EntityType>
	concept IsCreatable = requires(SceneObjects & _scene)
	{
		_scene.CreateEntity<EntityType>();
	};

	TEST(Entities, FactoryCreatesDerivedTypes)
	{
		SceneObjects scene;

		EntityId standard_id = scene.CreateEntity<StandardProjectile>();
		EntityId heavy_id = scene.CreateEntity<HeavyProjectile>();

		EXPECT_EQ(2, scene.GetLiveCount());
		EXPECT_NE(standard_id.slot, heavy_id.slot);
		EXPECT_NE(nullptr, scene.Get(standard_id));
		EXPECT_NE(nullptr, scene.Get(heavy_id));
	}

	TEST(Entities, VirtualDrawDispatchWithoutRTTI)
	{
		TestEntity test_entity;
		GameEntity& entity = test_entity;

		entity.Draw();
		entity.Draw();

		EXPECT_EQ(2, test_entity.GetDrawCount());
	}

	TEST(Entities, ProjectileProfilesAreDistinct)
	{
		StandardProjectile standard;
		HeavyProjectile heavy;

		standard.ConfigurePhysics();
		heavy.ConfigurePhysics();

		EXPECT_NEAR(1.0, standard.GetBody().getMass(), 1e-4);
		EXPECT_NEAR(0.28, standard.GetSphere().radius, 1e-4);
		EXPECT_NEAR(2.0, heavy.GetBody().getMass(), 1e-4);
		EXPECT_NEAR(0.36, heavy.GetSphere().radius, 1e-4);
		EXPECT_EQ(&standard.GetBody(), standard.GetSphere().body);
		EXPECT_EQ(&heavy.GetBody(), heavy.GetSphere().body);
	}

	TEST(Entities, ConstrainedFactoryRejectsUnrelatedTypes)
	{
		static_assert(IsCreatable<StandardProjectile>);
		static_assert(!IsCreatable<int>);

		SceneObjects scene;
		EntityId id = scene.CreateEntity<StandardProjectile>();

		EXPECT_NE(nullptr, scene.Get(id));
	}

}  