#pragma once

struct GameContext;

class IGameState;

class GameStateMachine
{
public:

	explicit GameStateMachine(GameContext& context);

	void start(IGameState& initial);
	bool transition(IGameState& next);
	void update(float dt);

	IGameState* current() const { return current_; }

private:
	GameContext& context_;
	IGameState* current_ = nullptr;
	IGameState* pending_ = nullptr;

	bool inTransition_ = false;
};

