#include "Player.h"
#include "conio.h"

void Player::ShipPlacement()
{
    for (int i = 0; i < m_ships.size(); i++)
    {
        bool notPlaced = true;
        m_Board.SpawnShip(m_ships[i]);
        while (!notPlaced)
        {
            if (_kbhit())
            {
                char h = _getch();
                if (h == 'w')
                {

                }
                if (h == 'a')
                {
                }
                if (h == 's')
                {
                }
                if (h == 'd')
                {
                }
                if (h == 'f')
                {
                    notPlaced = false;
                }
            }
        }
    }

}


