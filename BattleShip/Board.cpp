#include "Board.h"
#include <vector>
#include <iostream>

using std::vector;
using std::cout;
using std::endl;

vector<vector<char>>& Board::SpawnBoard()
{
	for (int i = 0; i < m_nbrRows; i++)
	{
		m_board.push_back(vector<char>());
		for (int j = 0; j < m_nbrColumns; j++)
		{
			m_board[i].push_back('.');
		}
	}
	return m_board;
}

void Board::ShowBoard()
{
	cout << "         A  B  C  D  E  F  G  H  I  J   " << endl;
	cout << "       /------------------------------\\" << endl;
	for (int i = 0; i < m_nbrRows; i++)
	{
		if (i + 1 == 10)
			cout << "     " << i + 1 << "|";
		else cout << "     " << i + 1 << " |";
		
		for (int j = 0; j < m_nbrColumns; j++)
		{
			cout << " " << m_board[i][j] << " ";
		}
		cout << "|" << endl;
	}
	cout << "       \\------------------------------/" << endl;
}

void Board::ShipDrawing()
{
	
	cout << "               @@@@@@@@@" << endl;
	cout << "                    __\\_\\__" << endl;
	cout << "         ___________|_____|___________" << endl;
	cout << "          \\                         /" << endl;
	cout << "           \\  O  O  O  O  O  O  O  /" << endl;
	cout << " ^^^^^^^^^^^\\_____________________/^^^^^^^^^^^" << endl;

}

void Board::MoveShip(int shipLength, int directionHorizontal, int directionVertical, vector<vector<char>> previousBoard)
{
	if (OutOfBoundValidation(shipLength, directionHorizontal, directionVertical))
	{
		m_board = previousBoard;

		m_lastShipPos.first += directionVertical;
		m_lastShipPos.second += directionHorizontal;

		/*New position ship */
		if (m_isShipVertical)
		{
			for (int i = 0; i < shipLength; i++)
			{
				m_board[m_lastShipPos.first + i][m_lastShipPos.second] = 'S';
			}
		}
		if (m_isShipVertical == false)
		{
			for (int i = 0; i < shipLength; i++)
			{
				m_board[m_lastShipPos.first][m_lastShipPos.second + i] = 'S';
			}
		}
	}
}

void Board::RotateShip(int shipLength, vector<vector<char>> previousBoard)
{
	if (OutOfBoundValidation(shipLength, 0, 0))
	{
		m_board = previousBoard;

		if (m_isShipVertical)
		{
			for (int i = 0; i < shipLength; i++)
			{
				m_board[m_lastShipPos.first][m_lastShipPos.second + i] = 'S';
			}
		}

		if (m_isShipVertical == false)
		{
			for (int i = 0; i < shipLength; i++)
			{
				m_board[m_lastShipPos.first + i][m_lastShipPos.second] = 'S';
			}
		}

		m_isShipVertical = !m_isShipVertical;
	}
}

bool Board::PlacementValidation(int shipLength, vector<vector<char>> previousBoard)
{
	if (m_isShipVertical)
	{
		for (int i = 0; i < shipLength; i++)
		{
			if (previousBoard[m_lastShipPos.first + i][m_lastShipPos.second] == 'S')
				return false;
		}
	}
	if (m_isShipVertical == false)
	{
		for (int i = 0; i < shipLength; i++)
		{
			if (previousBoard[m_lastShipPos.first][m_lastShipPos.second + i] == 'S')
				return false;
		}
	}
	return true;
}

bool Board::OutOfBoundValidation(int shipLength, int directionHorizontal, int directionVertical)
{
	if (m_isShipVertical)
	{
		if (directionHorizontal == -1)
		{
			if (m_lastShipPos.second - 1 < 0)
				return false;
		}
		if (directionHorizontal == 1)
		{
			if (m_lastShipPos.second + 1 >= m_nbrColumns)
				return false;
		}
		if (directionVertical == -1)
		{
			if (m_lastShipPos.first - 1 < 0)
				return false;
		}
		if (directionVertical == 1)
		{
			if (m_lastShipPos.first + shipLength >= m_nbrRows) // do not remove 1 boat part since nrbRow is 10 and not 9
				return false;
		}
		if (directionHorizontal == 0 && directionVertical == 0)
		{
			if (m_lastShipPos.second + shipLength - 1 >= m_nbrColumns)
				return false;
		}
	}
	if (m_isShipVertical == false)
	{
		if (directionHorizontal == -1)
		{
			if (m_lastShipPos.second - 1 < 0)
				return false;
		}
		if (directionHorizontal == 1)
		{
			if (m_lastShipPos.second + shipLength >= m_nbrColumns) // do not remove 1 boat part since nrbcoilumn is 10 and not 9
				return false;
		}
		if (directionVertical == -1)
		{
			if (m_lastShipPos.first - 1 < 0)
				return false;
		}
		if (directionVertical == 1)
		{
			if (m_lastShipPos.first + 1 >= m_nbrRows)
				return false;
		}
		if (directionHorizontal == 0 && directionVertical == 0)
		{
			if (m_lastShipPos.first + shipLength - 1 >= m_nbrRows)
				return false;
		}
	}
	
	return true;
}

bool Board::TargetPositionValidation(int directionHor, int directionVer)
{
	if (directionHor == 1)
	{
		if (m_lastTargetPos.second + 1 >= m_nbrColumns)
			return false;
	}
	if (directionHor == -1)
	{
		if (m_lastTargetPos.second - 1 < 0)
			return false;
	}
	if (directionVer == 1)
	{
		if (m_lastTargetPos.first + 1 >= m_nbrRows)
			return false;
	}
	if (directionVer == -1)
	{
		if (m_lastTargetPos.first - 1 < 0)
			return false;
	}

	return true;
}

void Board::MoveTarget(int directionHor, int directionVer, vector<vector<char>> previousBoard)
{
	if (TargetPositionValidation(directionHor, directionVer))
	{
		m_board = previousBoard;

		m_board[m_lastTargetPos.first + directionVer][m_lastTargetPos.second + directionHor] = 'X';

		m_lastTargetPos.first += directionVer;
		m_lastTargetPos.second += directionHor;

	}
}

vector<vector<char>>& Board::GetBoard()
{
	return m_board;
}

vector<vector<char>> Board::GetBoardCopy()
{
	return m_board;
}

void Board::SetCase(const int i, const int j, char character)
{
	m_board[i][j] = character;
}