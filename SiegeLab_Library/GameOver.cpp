#include "pch.h"

#include "GameOver.h"
#include "GameContext.h"

void GameOver::onEnter(GameContext& context)
{
	context.restartGame = false;
}

void GameOver::onExit(GameContext& context)
{
}

void GameOver::update(GameContext& context, float dt)
{
	if (context.rPressed)
		context.restartGame = true;
}
