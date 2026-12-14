#include "CPU.h"
#include <cstdlib>
#include <ctime>


void CPU::InitDefenseBoard()
{
    m_DefenseBoard.SpawnBoard();

    for (int i = 0; i < m_Ships.m_shipsLength.size(); i++)
    {
        m_randomOrientation = rand() % 2;
        m_previousDefenseBoard = m_DefenseBoard.GetBoardCopy();

        if (m_randomOrientation == 0)/*vertical position*/
        {
            m_DefenseBoard.m_isShipVertical = true;
            do
            {
                m_randIndexHor = rand() % (10 - m_Ships.m_shipsLength[i]);
                m_randIndexVer = rand() % 10;
                m_DefenseBoard.m_lastShipPos.first = m_randIndexHor;
                m_DefenseBoard.m_lastShipPos.second = m_randIndexVer;
            } while (m_DefenseBoard.PlacementValidation(m_Ships.m_shipsLength[i], m_previousDefenseBoard) == false);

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
            } while (m_DefenseBoard.PlacementValidation(m_Ships.m_shipsLength[i], m_previousDefenseBoard) == false);

            vector<char> ship = m_Ships.SpawnShip(i);
            for (int j = 0; j < ship.size(); j++)
            {
                m_DefenseBoard.SetCase(m_randIndexHor, m_randIndexVer + j, ship[j]);
                m_totalLife++;
            }
        }
    }
}

void CPU::InitAttackBoard()
{
    m_previousAttackBoard = m_AttackBoard.SpawnBoard();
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
    if (m_hasHit)
    {
        do
        {
            bool outOfBoundValdidation = false;
            do
            {
                int randDir = rand() % 4;

                if (randDir == 0 && AttackBoard().TargetPositionValidation(-1, 0))
                {
                    m_attIndexHor -= 1;
                    outOfBoundValdidation = true;
                }
                if (randDir == 1 && AttackBoard().TargetPositionValidation(1, 0))
                {
                    m_attIndexHor += 1;
                    outOfBoundValdidation = true;
                }
                if (randDir == 2 && AttackBoard().TargetPositionValidation(0, -1))
                {
                    m_attIndexVer -= 1;
                    outOfBoundValdidation = true;
                }
                if (randDir == 3 && AttackBoard().TargetPositionValidation(0, 1))
                {
                    m_attIndexVer += 1;
                    outOfBoundValdidation = true;
                }
            } while (outOfBoundValdidation = false);
        } while (m_previousAttackBoard[m_attIndexHor][m_attIndexVer] == 'X' ||
                 m_previousAttackBoard[m_attIndexHor][m_attIndexVer] == 'O');
    }
    else
    {
        do
        {
            m_attIndexHor = rand() % 10;
            m_attIndexVer = rand() % 10;
        } while (m_previousAttackBoard[m_attIndexHor][m_attIndexVer] == 'X' ||
                 m_previousAttackBoard[m_attIndexHor][m_attIndexVer] == 'O');
    }

    pair<int, int> randAtt;
    randAtt.first = m_attIndexHor;
    randAtt.second = m_attIndexVer;

    return randAtt;
}

void CPU::AttackResults(char character)
{
    AttackBoard().SetCase(m_attIndexHor, m_attIndexVer, character);
    m_previousAttackBoard = AttackBoard().GetBoard();
}

bool CPU::IsTargetHit(pair<int, int> index)
{
    if (DefenseBoard().GetBoard()[index.first][index.second] == 'S')
    {
        m_totalLife--;
        DefenseBoard().SetCase(index.first, index.second, 'X');
        return true;
    }
    else
    {
        DefenseBoard().SetCase(index.first, index.second, 'O');
        return false;
    }
}