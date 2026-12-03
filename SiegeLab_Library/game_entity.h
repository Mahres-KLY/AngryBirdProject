#ifndef SIEGELAB_LIBRARY_GAME_ENTITY_H_
#define SIEGELAB_LIBRARY_GAME_ENTITY_H_

#include <cyclone/body.h>

namespace siege_lab
{

	class GameEntity
	{
	public:
		virtual ~GameEntity() = default;

		virtual void ConfigurePhysics() = 0;
		virtual void Draw() const = 0;
		cyclone::RigidBody& GetBody() { return m_body; }
		const cyclone::RigidBody& GetBody() const { return m_body; }

	private:
		cyclone::RigidBody        m_body;
	};

} 

#endif 