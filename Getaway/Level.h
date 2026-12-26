#pragma once
#include <vector>
#include <string>

class Player;
class Police;

class Level
{
public:
	Level();
	bool IsWall(int X, int Y) const;
	bool IsSafehouse(int X, int Y) const;
	void Draw(const Player& ThePlayer, const Police& ThePolice) const;

private:
	std::vector<std::string> Map;
};