#include "pch.h"

#include "PlayGame.h"
#include "GameContext.h"
#include "GameOver.h"
#include "GameStateMachine.h"

void PlayGame::onEnter(GameContext& context)
{
	context.idleTime = 0.0f;
}

void PlayGame::onExit(GameContext& context)
{
}

void PlayGame::update(GameContext& context, float dt)
{
	if (context.cageDestroyed) {
		context.gameOverState->setResult(true);
		context.machine->transition(*context.gameOverState);
		return;
	}

	if (context.shotsCount <= 0 && context.bodiesSettled) {
		context.gameOverState->setResult(false);
		context.machine->transition(*context.gameOverState);
		return;
	}

	if (context.bodiesSettled)
		context.idleTime += dt;
	else
		context.idleTime = 0.0f;

	if (context.idleTime >= TimeLimit)
	{
		context.gameOverState->setResult(false);
		context.machine->transition(*context.gameOverState);
	}
}