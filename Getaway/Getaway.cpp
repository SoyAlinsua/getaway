#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include <cstdlib>
#include <Windows.h>

int main()
{
	std::vector<std::string> Map =
	{
		"####################",
		"#..................#",
		"#.#####....#####...#",
		"#.#...#....#.......#",
		"#.#...######...###.#",
		"#..................#",
		"####################"

	};

	int PlayerX = 1;
	int PlayerY = 1;

	bool bRunning = true;

	while (bRunning)
	{
		COORD TopLeft = { 0, 0 };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), TopLeft); // Go Back to the Top-Left corner.

		for (int Y = 0; Y < Map.size(); Y++)
		{
			for (int X = 0; X < Map[Y].size(); X++)
			{
				if (X == PlayerX && Y == PlayerY)
				{
					std::cout << "@";
				}
				else
				{
					std::cout << Map[Y][X];
				}
			}

			std::cout << "\n";
		}

		std::cout << "\nPosition: " << PlayerX << ", " << PlayerY << "   \n";

		char Key = _getch();

		while (_kbhit()) // To avoid extra presses.
		{
			(void)_getch();
		}

		int NewX = PlayerX;
		int NewY = PlayerY;

		switch (Key)
		{
		case 'w':
		case 'W':
			NewY--;
			break;

		case 's':
		case 'S':
			NewY++;
			break;

		case 'a':
		case 'A':
			NewX--;
			break;

		case 'd':
		case 'D':
			NewX++;
			break;

		case 'q':
		case 'Q':
			bRunning = false;
			break;
		}

		if (Map[NewY][NewX] != '#')
		{
			PlayerX = NewX;
			PlayerY = NewY;
		}
	}
	
	return 0;
}