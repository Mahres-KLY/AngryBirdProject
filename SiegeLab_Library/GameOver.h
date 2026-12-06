#pragma once

#include "IGameState.h"

class GameOver : public IGameState
{
public:
	void setResult(bool victory) { victory_ = victory; }
	bool isVictory() const { return victory_; }

	void onEnter(GameContext& context) override;
	void onExit(GameContext& context) override;
	void update(GameContext& context, float dt) override;

private:
	bool victory_ = false;
};

