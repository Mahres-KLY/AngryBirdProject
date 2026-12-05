#include "pch.h"

#include "Start.h"
#include "GameContext.h"
#include "GameStateMachine.h"
#include "PlayGame.h"

void Start::onEnter(GameContext&) {}
void Start::onExit(GameContext&) {}
void Start::update(GameContext& context, float) {
	if (context.enterPressed)
		context.machine->transition(*context.playingState);
}
