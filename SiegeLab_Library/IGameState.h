#pragma once

struct GameContext;

class IGameState
{
public:
	virtual ~IGameState() = default;
	virtual void onEnter(GameContext& context) = 0;
	virtual void onExit(GameContext& context) = 0;
	virtual void update(GameContext& context, float dt) = 0;
};

