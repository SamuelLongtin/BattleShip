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
	m_Player.InitDefenseBoard();

	FirstPlayer();

	while (m_gameOn)
	{
		if (m_playerTurn)
			PlayerAttack();
		else CPUAttack();

		IsGameOver();

		m_Player.PrintBoards();

		if (m_gameOn)
			m_playerTurn = !m_playerTurn;
	}
	EndGame();
}

void Game::GameIntroMessage()
{
	cout << "Bienvenue au jeu de Battleship !" << endl;
	cout << endl;
	cout << "Le but du jeu est de detruire tous les navires ennemies avant qu'il ne detruise les votres !" << endl;
	cout << "- Vous ne pouvez pas voir l'emplacement des navires de l'adversaire." << endl;
	cout << "- Vous aller placer vos navires sur votre plateau de 10 x 10 cases." << endl;
	cout << "- Vous et l'ennemi avez les memes 5 navires:" << endl;
	cout << "- Un Carrier (5 vies), un Battleship (4 vies), un Destroyer (3 vies)," << endl;
	cout << "un Submarine (3 vies) et un Patrol Boat (2 vies)." << endl;
	cout << "- Vous jouez chacun votre tour sur une case precise, X est un 'hit' et O est un 'miss'." << endl;
	cout << "- 'W''A''S''D' pour deplacer les navires et le curseur d'attaque, 'R' pour tourner le navire et 'F' pour confirmer." << endl;
	cout << endl;
	cout << "Que le meilleur Capitaine gagne !" << endl;
}

void Game::FirstPlayer()
{
	int first = rand() % 2;
	if (first == 0)
		m_playerTurn = true;
	else m_playerTurn = false;

	m_gameOn = true;
}

void Game::PlayerAttack()
{
	m_Player.AttackTargetMove();
	if (m_CPU.IsTargetHit(m_Player.AttackAt()))
		m_Player.AttackResults('X');
	else m_Player.AttackResults('O');
}

void Game::CPUAttack()
{
	if (m_Player.IsTargetHit(m_CPU.AttackAt()))
	{
		m_CPU.m_hasHit = true;
		m_CPU.AttackResults('X');
	}
	else
	{
		m_CPU.m_hasHit = false;
		m_CPU.AttackResults('O');
	}
}

void Game::IsGameOver()
{
	if (m_Player.m_totalLife == 0)
	{
		m_playerWin = false;
		m_gameOn = false;
	}
	else if (m_CPU.m_totalLife == 0)
	{
		m_playerWin = true;
		m_gameOn = false;
	}
}

void Game::EndGame()
{
	if (m_playerTurn)
	{
		cout << "Felicitation! Vous avez triomphe du Capitaine adverse...La mer est a vous..." << endl;
	}
	else
	{
		cout << "Le Capitaine ennemie vous a vaincu...La mer lui appartient..." << endl;
	}

	cout << "Rejouer = Appuyez sur 'R'" << endl;
	cout << "Quitter = Appuyez sur 'Q'" << endl;
	if (m_Player.Replay())
	{
		system("cls");
		Game game;
	}
}