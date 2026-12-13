#include "Ships.h"
#include <vector>

using std::vector;

vector<char> Ships::SpawnShip(int shipLengthIndex)
{
	vector<char> ship;
	for (int i = 0; i < m_shipsLength[shipLengthIndex]; i++)
		ship.push_back('S');
	return ship;
}


