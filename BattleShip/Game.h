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
	void FirstPlayer();
	void IsGameOver();

	bool m_gameOn = false;
	bool m_playerTurn;
	bool m_playerWin;
public:
	Game();
};

