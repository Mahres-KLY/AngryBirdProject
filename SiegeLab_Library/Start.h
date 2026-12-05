#pragma once

#include "IGameState.h"

class Start : public IGameState
{
public:
	void onEnter(GameContext& context) override;
	void onExit(GameContext& context)override;
	void update(GameContext& context, float dt)override;
};

