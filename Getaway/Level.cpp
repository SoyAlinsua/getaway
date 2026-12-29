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

	Rng.seed(std::random_device{}());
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

bool Level::IsMoney(int X, int Y) const
{
	if (Y < 0 || Y >= static_cast<int>(Map.size()) ||
		X < 0 || X >= static_cast<int>(Map[Y].size()))
	{
		return false;
	}

	return Map[Y][X] == '$';
}

void Level::PickUpMoney(int X, int Y)
{
	if (Y < 0 || Y >= static_cast<int>(Map.size()) ||
		X < 0 || X >= static_cast<int>(Map[Y].size()))
	{
		return;
	}

	Map[Y][X] = '.';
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

void Level::PlaceMoney(int Count)
{
	// Clear the leftover money from the last round
	for (int Y = 0; Y < static_cast<int>(Map.size()); Y++)
	{
		for (int X = 0; X < static_cast<int>(Map[Y].size()); X++)
		{
			if (Map[Y][X] == '$')
			{
				Map[Y][X] = '.';
			}
		}
	}

	std::uniform_int_distribution<int> RandomX(0, static_cast<int>(Map[0].size()) - 1);
	std::uniform_int_distribution<int> RandomY(0, static_cast<int>(Map.size()) - 1);

	// Place each coin on a free floor tile, never on a start position
	for (int i = 0; i < Count; i++)
	{
		int X = RandomX(Rng);
		int Y = RandomY(Rng);

		while (Map[Y][X] != '.' || (X == 1 && Y == 1) || (X == 17 && Y == 5))
		{
			X = RandomX(Rng);
			Y = RandomY(Rng);
		}

		Map[Y][X] = '$';
	}
}