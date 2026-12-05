#pragma once

#include "IGameState.h"

class PlayGame : IGameState
{
public:
	void onEnter(GameContext& context) override;
	void onExit(GameContext& context) override;
	void update(GameContext& context, float dt) override;

private:
	static constexpr float TimeLimit = 15.0f;
};

