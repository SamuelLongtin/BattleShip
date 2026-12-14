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

	vector<vector<char>> m_previousDefenseBoard;
	vector<vector<char>> m_previousAttackBoard;
public:
	Board m_DefenseBoard;
	Board m_AttackBoard;

	pair<int, int> m_firedPos = { 0, 0 };
	bool m_placingShips = true;
	int m_totalLife = 0;

	void PrintBoards();
	void InitDefenseBoard();
	void InitAttackBoard();
	void DefenseShipPlacement(int shipLength);
	void AttackTargetMove();
	void AttackResults(char character);

	bool Replay();
	bool IsTargetHit(pair<int, int> index);

	Board& DefenseBoard();
	Board& AttackBoard();

	pair<int, int> AttackAt();
};

