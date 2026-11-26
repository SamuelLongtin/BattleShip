#include "Board.h"
#include <iostream>

using std::cout;
using std::endl;

Board::Board()
{
	for (int i = 0; i < m_nbrRows; i++)
	{
		m_board.push_back(vector<char>());
		for (int j = 0; j < m_nbrColumns; j++)
		{
			m_board[i].push_back('.');
		}
	}	
}

void Board::ShowBoard()
{
	cout << "       /------------------------------\\" << endl;
	for (int i = 0; i < m_nbrRows; i++)
	{
		cout << "       |";
		for (int j = 0; j < m_nbrColumns; j++)
		{
			cout << " " << m_board[i][j] << " ";
		}
		cout << "|" << endl;
	}
	cout << "       \\------------------------------/" << endl;
}

void Board::SpawnShip(const int& shipLength)
{
	for (int i = 0; i < shipLength; i++)
		m_board[m_spawnRow + i][m_spawnColumn] = 'S';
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

void Board::Move(int& targetSize, int& directionHorizontal, int& directionVertical)
{
	for (int i = 0; i < targetSize; i++)
	{
		m_board[5][5];
	}
}