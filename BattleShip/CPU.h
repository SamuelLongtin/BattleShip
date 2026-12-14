#pragma once
#include <vector>
#include "Ships.h"
#include "Board.h"
#include "Player.h"

using std::vector;

class CPU
{
private:
	Ships m_Ships;

	int m_randomOrientation = 0;
	int m_randIndexHor = 0;
	int m_randIndexVer = 0;

	vector<vector<char>> m_previousDefenseBoard;
	vector<vector<char>> m_previousAttackBoard;
public:
	Board m_DefenseBoard;
	Board m_AttackBoard;

	int m_attIndexHor = 0;
	int m_attIndexVer = 0;
	int m_totalLife = 0;

	bool m_hasHit = false;

	void PrintBoards();
	void InitDefenseBoard();
	void InitAttackBoard();
	void AttackResults(char character);

	bool IsTargetHit(pair<int, int> index);

	pair<int, int> AttackAt();

	Board& AttackBoard();
	Board& DefenseBoard();
};

