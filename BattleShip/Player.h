#pragma once
#include "PlayerShipBoard.h"

using std::vector;

class Player
{
private:
	PlayerShipBoard m_Board;
	float m_length;
	bool PlacementValidation();


public:
	const vector<int> m_ships = { 5, 4, 3, 3, 2 };
	void ShipPlacement();
};

