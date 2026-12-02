#pragma once
#include "Player.h"
#include "CPU.h"
#include "Board.h"

class Game
{
private:
	Player m_Player;
	CPU m_CPU;
	Board m_Board;
	Board m_enemyBoard;
	Board m_CPUBoard;
	

	void GameIntroMessage();
	void GameEnd();
public:

	Game();
};

