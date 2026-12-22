#pragma once

class Level;

class Player
{
public:
	Player(int InX, int InY);
	int GetX() const;
	int GetY() const;
	void TryMove(int DX, int DY, const Level& TheLevel);

private:
	int X;
	int Y;
};