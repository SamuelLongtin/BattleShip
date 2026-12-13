#pragma once
#include <vector>

using std::vector;

class Ships
{
private:

public:
	vector<char> SpawnShip(int shipLengthIndex);
	const vector<int> m_shipsLength = { 5, 4, 3, 3, 2 };
};

