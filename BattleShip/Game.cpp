#include "Game.h"
#include <iostream>

using std::cout;
using std::endl;

Game::Game()
{
	srand(time(0));

	GameIntroMessage();

	system("pause");
	system("cls");

	m_CPU.InitDefenseBoard();
	m_CPU.InitAttackBoard();
	m_Player.InitAttackBoard();
	while (m_Player.m_placingShips)
	{
		m_Player.InitDefenseBoard();
	}

	m_gameOn = true;

	int first = rand() % 2;
	if (first == 0)
		m_playerTurn = true;
	else m_playerTurn = false;

	while (m_gameOn)
	{
		if (m_playerTurn)
		{
			m_Player.AttackTargetMove();

			if (m_CPU.IsTargetHit(m_Player.AttackAt()))
				m_Player.AttackBoard().SetCase(m_Player.AttackAt().first, m_Player.AttackAt().second, 'X');
			else m_Player.AttackBoard().SetCase(m_Player.AttackAt().first, m_Player.AttackAt().second, 'O');
		}
		else
		{
			if (m_Player.IsTargetHit(m_CPU.AttackAt()))
				m_Player.DefenseBoard().SetCase(m_Player.AttackAt().first, m_Player.AttackAt().second, 'X');
			else m_Player.DefenseBoard().SetCase(m_Player.AttackAt().first, m_Player.AttackAt().second, 'O');
		}
		if (m_Player.m_totalLife == 0 || m_CPU.m_totalLife == 0)
			m_gameOn = false;

		m_Player.PrintBoards();
		m_playerTurn = !m_playerTurn;
	}
	EndGame();
}

void Game::GameIntroMessage()
{
	cout << "Bienvenue au jeu de Battleship !" << endl;
	cout << "Le but du jeu est de detruire tous les navires ennemies avant qu'il ne detruise les votres !" << endl;
	cout << "Vous ne pouvez pas voir l'emplacement des navires de l'adversaire." << endl;
	cout << "Vous aller placer vos navires sur votre plateau de 10 x 10 cases." << endl;
	cout << "Vous et l'ennemi avez les memes 5 navires:" << endl;
	cout << "Un Carrier (5 vies), un Battleship (4 vies), un Destroyer (3 vies)," << endl;
	cout << "un Submarine (3 vies) et un Patrol Boat (2 vies)." << endl;
	cout << "Vous jouez chacun votre tour sur une case precise, X est un 'hit' et O est un 'miss'." << endl;
	cout << "WASD pour deplacer les navires et le curseur et Enter pour confirmer." << endl;
	cout << "Que le meilleur Capitaine gagne !" << endl;
}

void Game::EndGame()
{
	if (m_playerTurn)
	{
		cout << "Felicitation! Vous avez triomphe du Capitaine adverse. La mer est a vous..." << endl;
	}
	else
	{
		cout << "Le Capitaine ennemie vous a vaincu...La mer lui appartient..." << endl;
	}
}