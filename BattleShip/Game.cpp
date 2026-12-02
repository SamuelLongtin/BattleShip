#include "Game.h"
#include <iostream>

using std::cout;
using std::endl;

Game::Game()
{
	GameIntroMessage();

	system("pause");
	system("cls");
	
	m_Board.ShowBoard();
	m_Board.ShipDrawing();
	m_Board.ShowBoard();
	m_Board.SpawnShip(m_Player.m_ships[0]);

	system("pause");
	system("cls");


	//m_Player.ShipPlacement();

}

void Game::GameEnd()
{
	
}

void Game::GameIntroMessage()
{
	cout << "Bienvenue au jeu de Battleship !" << endl;
	cout << "Le but du jeu est de detruire tous les navires ennemies avant qu'il ne detruise les votres !" << endl;
	cout << "Vous ne pouvez pas voir l'emplacement des navires de l'adversaire." << endl;
	cout << "Vous aller placer vos navires sur votre plateau de 10 x 10 cases." << endl;
	cout << "Vous et l'ennemi avez les memes 5 navires:" << endl;
	cout << "Un Carrier (5 trous), un Battleship (4 trous), un Destroyer (3 trous)," << endl;
	cout << "un Submarine (3 trous) et un Patrol Boat (2 trous)." << endl;
	cout << "Vous jouez chacun votre tour sur une case precise, X est un 'hit' et O est un 'miss'." << endl;
	cout << "WASD pour deplacer les navires et le curseur et Enter pour confirmer." << endl;
	cout << "Que le meilleur Capitaine gagne !" << endl;
}