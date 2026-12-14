#pragma once
#include <vector>
#include "Ships.h"

using std::vector;
using std::pair;

class Board
{
private:
	Ships m_Ships;

	vector<vector<char>> m_board;

	const int m_nbrRows = 10;
	const int m_nbrColumns = 10;
public:
	bool m_isShipVertical = true;

	pair<int, int> m_lastShipPos = { 5, 5 };
	pair<int, int> m_lastTargetPos = { 5, 5 };

	void ShipDrawing();
	void ShowBoard();
	void RotateShip(int shipLength, vector<vector<char>> previousBoard);
	void MoveShip(int shipLength, int directionHorizontal, int directionVertical, vector<vector<char>> previousBoard);
	void MoveTarget(int directionHor, int directionVer, vector<vector<char>> previousBoard);
	void SetCase(const int i, const int j, char character);

	bool OutOfBoundValidation(int shipLength, int directionHorizontal, int directionVertical);
	bool PlacementValidation(int shipLength, vector<vector<char>> previousBoard);
	bool PlacementValidationCPU(int shipLength, vector<vector<char>> previousBoard);
	bool TargetPositionValidation(int directionHor, int directionVer);

	vector<vector<char>>& SpawnBoard();
	vector<vector<char>>& GetBoard();
	vector<vector<char>> GetBoardCopy();
};

