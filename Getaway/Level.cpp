#include <iostream>
#include "Level.h"
#include "Player.h"

Level::Level()
{
	Map =
	{
		"####################",
		"#..................#",
		"#.#####....#####...#",
		"#.#...#....#.......#",
		"#.#...######...###.#",
		"#..................#",
		"####################"
	};
}

bool Level::IsWall(int X, int Y) const
{
	return Map[Y][X] == '#';
}

void Level::Draw(const Player& ThePlayer) const
{
	for (int Y = 0; Y < static_cast<int>(Map.size()); Y++)
	{
		for (int X = 0; X < static_cast<int>(Map[Y].size()); X++)
		{
			if (X == ThePlayer.GetX() && Y == ThePlayer.GetY())
			{
				std::cout << '@';
			}
			else
			{
				std::cout << Map[Y][X];
			}
		}

		std::cout << "\n";
	}
}