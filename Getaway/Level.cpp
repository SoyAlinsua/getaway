#include <iostream>
#include <queue>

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
	return GetTile(X, Y) == '#';
}

bool Level::IsSafehouse(int X, int Y) const
{
	return GetTile(X, Y) == 'H';
}

bool Level::IsMoney(int X, int Y) const
{
	return GetTile(X, Y) == '$';
}

bool Level::IsInside(int X, int Y) const
{
	return Y >= 0 && Y < static_cast<int>(Map.size()) 
		&& X >= 0 && X < static_cast<int>(Map[Y].size());
}

void Level::PickUpMoney(int X, int Y)
{
	if (!IsInside(X, Y))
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

		while (GetTile(X, Y) != '.' || (X == 1 && Y == 1) || (X == 17 && Y == 5))
		{
			X = RandomX(Rng);
			Y = RandomY(Rng);
		}

		Map[Y][X] = '$';
	}
}

void Level::GetStepToward(int FromX, int FromY, int TargetX, int TargetY, int& OutDX, int& OutDY) const
{
	const int DirX[4] = { 1, -1, 0, 0 };
	const int DirY[4] = { 0, 0, 1, -1 };

	// Don't move (0,0 = stay)
	OutDX = 0;
	OutDY = 0;

	// Distance grid
	std::vector<std::vector<int>> Distance(Map.size(), std::vector<int>(Map[0].size(), -1));

	std::queue<std::pair<int, int>> ToVisit;

	Distance[TargetY][TargetX] = 0;
	ToVisit.push({ TargetX, TargetY });

	while (!ToVisit.empty())
	{
		std::pair<int, int> Tile = ToVisit.front();
		ToVisit.pop();

		int TileX = Tile.first;
		int TileY = Tile.second;

		for (int i = 0; i < 4; i++)
		{
			int NextX = TileX + DirX[i];
			int NextY = TileY + DirY[i];

			if (IsWall(NextX, NextY)) continue;
			if (Distance[NextY][NextX] != -1) continue;

			Distance[NextY][NextX] = Distance[TileY][TileX] + 1;
			ToVisit.push({ NextX, NextY });
		}
	}

	int Best = 9999;

	for (int i = 0; i < 4; i++)
	{
		int NextX = FromX + DirX[i];
		int NextY = FromY + DirY[i];

		if (IsWall(NextX, NextY)) continue;
		if (Distance[NextY][NextX] == -1) continue;

		if (Distance[NextY][NextX] < Best)
		{
			Best = Distance[NextY][NextX];
			OutDX = DirX[i];
			OutDY = DirY[i];
		}
	}
}

char Level::GetTile(int X, int Y) const
{
	if (!IsInside(X, Y))
	{
		return '#';
	}

	return Map[Y][X];
}