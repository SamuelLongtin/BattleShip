#pragma once
#include <vector>
#include "Ships.h"
#include "Board.h"
#include "CPU.h"

using std::vector;

class Player
{
private:
	Ships m_Ships;
	CPU m_CPU;

	vector<vector<char>> m_previousDefenseBoard;
	vector<vector<char>> m_previousAttackBoard;

public:
	Board m_DefenseBoard;
	Board m_AttackBoard;
	void PrintBoards();
	void InitDefenseBoard();
	void InitAttackBoard();
	bool m_placingShips = true;
	int m_totalLife = 0;
	pair<int, int> m_firedPos = { 0, 0 };
	void DefenseShipPlacement(int shipLength);
	void AttackTargetMove();
	bool IsTargetHit(pair<int, int> index);
	Board& DefenseBoard();
	Board& AttackBoard();
	pair<int, int> AttackAt();
};

