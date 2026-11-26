#pragma once
#include <vector>
#include "Player.h"
#include "CPU.h"

using std::vector;

class Board
{
private:
	//Player m_Player;
	const int m_nbrRows = 10;
	const int m_nbrColumns = 10;

	const int m_spawnRow = 5;
	const int m_spawnColumn = 5;

	vector<vector<char>> m_board;


public:

	const vector<int> m_ships = { 5, 4, 3, 3, 2 };
	Board();
	void Move(int& targetSize, int& directionHorizontal, int& directionVertical);
	void ShipDrawing();
	void ShowBoard();
	void SpawnShip(const int& shipLength);
};

