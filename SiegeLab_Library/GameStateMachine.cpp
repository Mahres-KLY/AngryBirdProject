#include "pch.h"

#include "GameStateMachine.h"
#include "GameContext.h"
#include "IGameState.h"

GameStateMachine::GameStateMachine(GameContext& context) : context_(context)
{
	context_.machine = this;
}

void GameStateMachine::start(IGameState& initial)
{
	if (current_ != nullptr || inTransition_)
		return;

	inTransition_ = true;

	current_ = &initial;
	current_->onEnter(context_);
	inTransition_ = false;
}

bool GameStateMachine::transition(IGameState& next)
{
	if (current_ == nullptr)
		return false;

	if (inTransition_) {
		pending_ = &next;
		return false;
	}
	
	if (&next == current_)
		return false;

	inTransition_ = true;
	IGameState* target = &next;
	while (target != nullptr) {
		pending_ = nullptr;

		if (target != current_) {
			current_->onExit(context_);
			current_ = target;
			current_->onEnter(context_);
		}
		target = pending_;
	}
	inTransition_ = false;
	return true;
	
}

void GameStateMachine::update(float dt)
{
	if (current_ != nullptr && !inTransition_)
		current_->update(context_, dt);
}
