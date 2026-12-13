#pragma once
#include <vector>
#include "Ships.h"
#include "Board.h"

using std::vector;

class CPU
{
private:
	Ships m_Ships;
	int m_randomOrientation = 0;
	vector<vector<char>> m_previousBoard;

public:
	Board m_DefenseBoard;
	Board m_AttackBoard;
	void PrintBoards();
	void InitDefenseBoard();
	void InitAttackBoard();
	bool IsTargetHit(pair<int, int> index);
	pair<int, int> AttackAt();
	Board& AttackBoard();
	Board& DefenseBoard();
	int m_randIndexHor = 0;
	int m_randIndexVer = 0;
	int m_randAttIndexHor = 0;
	int m_randAttIndexVer = 0;
	int m_totalLife = 0;

};

