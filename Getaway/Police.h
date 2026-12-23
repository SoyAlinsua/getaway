#pragma once
#include <random>

class Level;

class Police
{
public:
	Police(int InX, int InY);
	int GetX() const;
	int GetY() const;
	void MoveRandomly(const Level& TheLevel);

private:
	int X;
	int Y;
	std::mt19937 Rng;
};