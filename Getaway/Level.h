#pragma once
#include <vector>
#include <string>

class Player;

class Level
{
public:
	Level();
	bool IsWall(int X, int Y) const;
	void Draw(const Player& ThePlayer) const;

private:
	std::vector<std::string> Map;
};