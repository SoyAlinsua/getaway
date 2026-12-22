#include "Player.h"
#include "Level.h"

Player::Player(int InX, int InY)
{
	X = InX;
	Y = InY;
}

void Player::TryMove(int DX, int DY, const Level& TheLevel)
{
	int NewX = X + DX;
	int NewY = Y + DY;

	if (TheLevel.IsWall(NewX, NewY))
	{
		return;
	}

	X = NewX;
	Y = NewY;
}

int Player::GetX() const
{
	return X;
}

int Player::GetY() const
{
	return Y;
}