#pragma once
#include "Player.h"
#include "CPU.h"
#include "Board.h"

class Game
{
private:
	Player m_Player;
	CPU m_CPU;
	void GameIntroMessage();
	void EndGame();
	bool m_gameOn = false;
	bool m_playerTurn;

public:
	Game();
};

