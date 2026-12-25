#include "Police.h"
#include "Level.h"
#include "Player.h"
#include <cstdlib>

Police::Police(int InX, int InY)
{
	X = InX;
	Y = InY;
	Rng.seed(std::random_device{}());
}

int Police::GetX() const
{
	return X;
}

int Police::GetY() const
{
	return Y;
}

void Police::MoveRandomly(const Level& TheLevel)
{
	std::uniform_int_distribution<int> Dist(0, 3);
	int Direction = Dist(Rng);

	int DX = 0;
	int DY = 0;

	switch (Direction)
	{
	case 0:
		DY = -1;
		break;
	case 1:
		DY = 1;
		break;
	case 2:
		DX = -1;
		break;
	case 3:
		DX = 1;
		break;
	}

	int NewX = X + DX;
	int NewY = Y + DY;

	if (!TheLevel.IsWall(NewX, NewY))
	{
		X = NewX;
		Y = NewY;
	}
}

void Police::ChasePlayer(const Player& ThePlayer, const Level& TheLevel)
{
	std::uniform_int_distribution<int> Roll(1, 10);
	int Chance = Roll(Rng);

	if (Chance <= 3)
	{
		MoveRandomly(TheLevel);
		return;
	}

	int DX = 0;
	if (ThePlayer.GetX() < GetX())
	{
		DX = -1;
	}
	else if (ThePlayer.GetX() > GetX())
	{
		DX = 1;
	}

	int DY = 0;
	if (ThePlayer.GetY() < GetY())
	{
		DY = -1;
	}
	else if (ThePlayer.GetY() > GetY())
	{
		DY = 1;
	}

	int GapX = std::abs(ThePlayer.GetX() - X);
	int GapY = std::abs(ThePlayer.GetY() - Y);

	int FirstDX = 0, FirstDY = 0;
	int SecondDX = 0, SecondDY = 0;

	if (GapX > GapY)
	{
		FirstDX = DX;
		SecondDY = DY;
	}
	else
	{
		FirstDY = DY;
		SecondDX = DX;
	}

	int NewX = X + FirstDX;
	int NewY = Y + FirstDY;

	if (!TheLevel.IsWall(NewX, NewY))
	{
		X = NewX;
		Y = NewY;
		return;
	}

	NewX = X + SecondDX;
	NewY = Y + SecondDY;

	if (!TheLevel.IsWall(NewX, NewY))
	{
		X = NewX;
		Y = NewY;
	}
}