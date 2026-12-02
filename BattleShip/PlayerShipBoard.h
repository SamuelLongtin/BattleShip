#pragma once
#include "Board.h"

class PlayerShipBoard
{
private:
	Board m_Board;
public:
	vector<vector<char>> m_playerShipPlacement;
	PlayerShipBoard();

	void SpawnShip(const int& shipLength);
};