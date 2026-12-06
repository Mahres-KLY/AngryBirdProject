#pragma once

class GameStateMachine;
class Start;
class PlayGame;
class GameOver;

struct GameContext
{
	GameStateMachine* machine = nullptr;
	Start* startState = nullptr;
	PlayGame* playingState = nullptr;
	GameOver* gameOverState = nullptr;

	bool enterPressed = false;
	bool rPressed = false;

	int shotsCount = 0;
	bool cageDestroyed = false;
	bool bodiesSettled = false;
	float idleTime = 0.0f;

	bool restartGame = false;
};