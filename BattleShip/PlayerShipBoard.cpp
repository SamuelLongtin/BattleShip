#include "PlayerShipBoard.h"

PlayerShipBoard::PlayerShipBoard()
{
}

void PlayerShipBoard::SpawnShip(const int& shipLength)
{
	m_Board.SpawnShip(shipLength);
}

	//if (m_Board.IsBoatThere(5, 5))
	//{
	//	m_Board.ReplaceCharacter(5, 5, 'X');
	//} 
	//else
	//{
	//	m_Board.ReplaceCharacter(5, 5, 'O');
	//}