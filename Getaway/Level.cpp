#include <iostream>
#include "Level.h"
#include "Police.h"
#include "Player.h"

Level::Level()
{
	Map =
	{
		"####################",
		"#..................#",
		"#.#####....#####...#",
		"#.#...#....#.H.....#",
		"#.#...######...###.#",
		"#..................#",
		"####################"
	};
}

bool Level::IsWall(int X, int Y) const
{
	if (Y < 0 || Y >= static_cast<int>(Map.size()) ||
		X < 0 || X >= static_cast<int>(Map[Y].size()))
	{
		return true;
	}

	return Map[Y][X] == '#';
}

bool Level::IsSafehouse(int X, int Y) const
{
	if (Y < 0 || Y >= static_cast<int>(Map.size()) ||
		X < 0 || X >= static_cast<int>(Map[Y].size()))
	{
		return false;
	}

	return Map[Y][X] == 'H';
}

void Level::Draw(const Player& ThePlayer, const Police& ThePolice) const
{
	for (int Y = 0; Y < static_cast<int>(Map.size()); Y++)
	{
		for (int X = 0; X < static_cast<int>(Map[Y].size()); X++)
		{
			if (X == ThePlayer.GetX() && Y == ThePlayer.GetY())
			{
				std::cout << '@';
			}
			else if (X == ThePolice.GetX() && Y == ThePolice.GetY())
			{
				std::cout << 'P';
			}
			else
			{
				std::cout << Map[Y][X];
			}
		}

		std::cout << "\n";
	}
}