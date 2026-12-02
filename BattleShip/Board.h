#pragma once
#include <vector>

using std::vector;
using std::pair;

class Board
{
private:
	const int m_nbrRows = 10;
	const int m_nbrColumns = 10;

	bool m_isShipVertical = true;


public:
	vector<vector<char>> m_board;
	pair<int, int> m_lastShipPosition = {5, 5};
	char m_lastGridChar = '.';
	
	Board();
	void Move(int& shipLength, int& directionHorizontal, int& directionVertical);
	void ShipDrawing();
	void ShowBoard();
	void SpawnShip(const int& shipLength);
	bool PlacementValidation(int& shipLength, int& directionHorizontal, int& directionVertical);
};

