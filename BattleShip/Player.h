#pragma once
#include "Board.h"

using std::vector;

class Player
{
private:
	//Board m_Board;
	float m_length;
	bool PlacementValidation();

public:
	void ShipPlacement();
};

