#include "Player.h"
#include "conio.h"
#include <cstdlib>

void Player::DefenseShipPlacement(int shipLength)
{
        bool notPlaced = true;
        while (notPlaced)
        {
            if (_kbhit())
            {
                char h = _getch();
                if (h == 'w')
                {
                    m_DefenseBoard.MoveShip(shipLength, 0, -1, m_previousDefenseBoard);
                }
                if (h == 'a')
                {
                    m_DefenseBoard.MoveShip(shipLength, -1, 0, m_previousDefenseBoard);
                }
                if (h == 's')
                {
                    m_DefenseBoard.MoveShip(shipLength, 0, 1, m_previousDefenseBoard);
                }
                if (h == 'd')
                {
                    m_DefenseBoard.MoveShip(shipLength, 1, 0, m_previousDefenseBoard);
                }
                if (h == 'r')
                {
                    m_DefenseBoard.RotateShip(shipLength, m_previousDefenseBoard);
                }
                if (h == 'f')
                {
                    if (m_DefenseBoard.PlacementValidation(shipLength, m_previousDefenseBoard))
                    {
                        m_DefenseBoard.m_lastShipPos.first = 5;
                        m_DefenseBoard.m_lastShipPos.second = 5;
                        m_DefenseBoard.m_isShipVertical = true;
                        notPlaced = false;
                    }
                }
                PrintBoards();
            }
        }
}

void Player::AttackTargetMove()
{
    bool fired = false;
    while (fired == false)
    {

        if (_kbhit())
        {
            char h = _getch();
            if (h == 'w')
            {
                m_AttackBoard.MoveTarget(0, -1, m_previousAttackBoard);
            }
            if (h == 'a')
            {
                m_AttackBoard.MoveTarget(-1, 0, m_previousAttackBoard);
            }
            if (h == 's')
            {
                m_AttackBoard.MoveTarget(0, 1, m_previousAttackBoard);
            }
            if (h == 'd')
            {
                m_AttackBoard.MoveTarget(1, 0, m_previousAttackBoard);
            }
            if (h == 'f')
            {
                if (m_previousAttackBoard[m_AttackBoard.m_lastTargetPos.first][m_AttackBoard.m_lastTargetPos.second] != 'X' &&
                    m_previousAttackBoard[m_AttackBoard.m_lastTargetPos.first][m_AttackBoard.m_lastTargetPos.second] != 'O')
                {
                    m_firedPos = m_AttackBoard.m_lastTargetPos;
                    m_AttackBoard.m_lastTargetPos.first = 5;
                    m_AttackBoard.m_lastTargetPos.second = 5;
                    AttackBoard().GetBoard();
                    fired = true;
                }
            }
            PrintBoards();
        }
    }
}

void Player::InitDefenseBoard()
{
    m_DefenseBoard.SpawnBoard();

    for (int i = 0; i < m_Ships.m_shipsLength.size(); i++)
    {
        m_previousDefenseBoard = m_DefenseBoard.GetBoardCopy();
        vector<char> ship = m_Ships.SpawnShip(i);
        for (int j = 0; j < ship.size(); j++)
        {
            m_DefenseBoard.SetCase(m_DefenseBoard.m_lastShipPos.first + j, m_DefenseBoard.m_lastShipPos.second, ship[j]);
            m_totalLife++;
        }
        PrintBoards();

        DefenseShipPlacement(m_Ships.m_shipsLength[i]);
    }
}

Board& Player::DefenseBoard()
{
    return m_DefenseBoard;
}

Board& Player::AttackBoard()
{
    return m_AttackBoard;
}

void Player::InitAttackBoard()
{
    m_previousAttackBoard = m_AttackBoard.SpawnBoard();
}

pair<int, int> Player::AttackAt()
{
    return m_firedPos;
}

void Player::AttackResults(char character)
{
    AttackBoard().SetCase(m_firedPos.first, m_firedPos.second, character);
    m_previousAttackBoard = AttackBoard().GetBoard();
}

bool Player::IsTargetHit(pair<int, int> index)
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

void Player::PrintBoards()
{
    system("cls");
    m_AttackBoard.ShowBoard();
    m_AttackBoard.ShipDrawing();
    m_DefenseBoard.ShowBoard();
}

bool Player::Replay()
{
    bool decision = true;
    while (decision == true)
    {
        if (_kbhit())
        {
            char h = _getch();
            if (h == 'r')
            {
                decision = false;
                return true;
            }
            if (h == 'q')
            {
                decision = false;
                return false;
            }
        }
    }
}
