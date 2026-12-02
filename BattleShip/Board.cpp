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

void Board::SpawnShip(const int& shipLength)
{
	for (int i = 0; i < shipLength; i++)
	{
		if (m_isShipVertical)
			m_board[m_lastShipPosition.first + i][m_lastShipPosition.second] = 'S';
		else m_board[m_lastShipPosition.first][m_lastShipPosition.second + i] = 'S';
	}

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

void Board::Move(int& shipLength, int& directionHorizontal, int& directionVertical)
{
	// 0. Assurer que le mouvement ne fait pas dépasser le bateau du board
	   ///  si cest le cas, return.

	// 1. Enleve celui qui est là présentement

	// 2. updater shipPositionI et J en fonction de ta direction
	
	// 3. Re-Ajoute le bateau dans le board à la nouvelle position
	    
	/*Last position ship destroy*/
	for (int i = 0; i < shipLength; i++)
	{
		if (directionVertical != 0)
			m_board[m_lastShipPosition.first + i][m_lastShipPosition.second] = m_lastGridChar;
		else if (directionHorizontal != 0)
			m_board[m_lastShipPosition.first][m_lastShipPosition.second + i] = m_lastGridChar;
	}

	m_lastShipPosition.first += directionVertical;
	m_lastShipPosition.second += directionHorizontal;

	/*New position ship */
	for (int i = 0; i < shipLength; i++)
		SpawnShip(shipLength);
}

bool Board::PlacementValidation(int& shipLength, int& directionHorizontal, int& directionVertical)
{
	if (m_lastShipPosition.first + shipLength + directionVertical < m_nbrRows)
		return true;
	else if (m_lastShipPosition.second + shipLength + directionHorizontal < m_nbrColumns)
		return true;
	return false;
}