#include "CPU.h"
#include <cstdlib>
#include <ctime>


void CPU::InitDefenseBoard()
{
    m_DefenseBoard.SpawnBoard();

    for (int i = 0; i < m_Ships.m_shipsLength.size(); i++)
    {
        m_randomOrientation = rand() % 2;
        m_previousBoard = m_DefenseBoard.GetBoardCopy();

        if (m_randomOrientation == 0)/*vertical position*/
        {
            m_DefenseBoard.m_isShipVertical = true;
            do
            {
                m_randIndexHor = rand() % (10 - m_Ships.m_shipsLength[i]);
                m_randIndexVer = rand() % 10;
                m_DefenseBoard.m_lastShipPos.first = m_randIndexHor;
                m_DefenseBoard.m_lastShipPos.second = m_randIndexVer;
            } while (m_DefenseBoard.PlacementValidation(m_Ships.m_shipsLength[i], m_previousBoard) == false);

            vector<char> ship = m_Ships.SpawnShip(i);
            for (int j = 0; j < ship.size(); j++)
            {
                m_DefenseBoard.SetCase(m_randIndexHor + j, m_randIndexVer, ship[j]);
                m_totalLife++;
            }
        }
        if (m_randomOrientation == 1)/*horizontal position*/
        {
            m_DefenseBoard.m_isShipVertical = false;
            do
            {
                m_randIndexHor = rand() % 10;
                m_randIndexVer = rand() % (10 - m_Ships.m_shipsLength[i]);
                m_DefenseBoard.m_lastShipPos.first = m_randIndexHor;
                m_DefenseBoard.m_lastShipPos.second = m_randIndexVer;
            } while (m_DefenseBoard.PlacementValidation(m_Ships.m_shipsLength[i], m_previousBoard) == false);

            vector<char> ship = m_Ships.SpawnShip(i);
            for (int j = 0; j < ship.size(); j++)
            {
                m_DefenseBoard.SetCase(m_randIndexHor, m_randIndexVer + j, ship[j]);
            }
        }
    }
}

void CPU::InitAttackBoard()
{
    m_AttackBoard.SpawnBoard();
}

Board& CPU::DefenseBoard()
{
    return m_DefenseBoard;
}

Board& CPU::AttackBoard()
{
    return m_AttackBoard;
}

pair<int, int> CPU::AttackAt()
{
    do
    {
        m_randAttIndexHor = rand() % 10;
        m_randAttIndexVer = rand() % 10;
    } while (m_AttackBoard.GetBoard()[m_randAttIndexHor][m_randAttIndexVer] == 'X' ||
             m_AttackBoard.GetBoard()[m_randAttIndexHor][m_randAttIndexVer] == 'O');

    pair<int, int> randAtt;
    randAtt.first = m_randAttIndexHor;
    randAtt.second = m_randAttIndexVer;

    return randAtt;

}

bool CPU::IsTargetHit(pair<int, int> index)
{
    if (DefenseBoard().GetBoard()[index.first][index.second] == 'S')
    {
        m_totalLife--;
        return true;
    }
    else return false;
}