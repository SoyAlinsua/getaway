#pragma once
#include <vector>
#include <string>
#include <random>

class Player;
class Police;

class Level
{
public:
	Level();
	bool IsWall(int X, int Y) const;
	bool IsSafehouse(int X, int Y) const;
	bool IsMoney(int X, int Y) const;
	void PickUpMoney(int X, int Y);
	void Draw(const Player& ThePlayer, const Police& ThePolice) const;
	void PlaceMoney(int Count);
	void GetStepToward(int FromX, int FromY, int TargetX, int TargetY, int& OutDX, int& OutDY) const;

private:
	std::vector<std::string> Map;
	std::mt19937 Rng;
	bool IsInside(int X, int Y) const;
	char GetTile(int X, int Y) const;
};