#include <iostream>
#include <conio.h>
#include <Windows.h>
#include "Level.h"
#include "Player.h"

int main()
{
	Level TheLevel;
	Player ThePlayer(1, 1);
	bool bRunning = true;

	while (bRunning)
	{
		// Redraw in place (no flicker)
		COORD TopLeft = { 0, 0 };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), TopLeft);

		TheLevel.Draw(ThePlayer);
		std::cout << "\nPosition: " << ThePlayer.GetX() << ", " << ThePlayer.GetY() << "   \n";

		//One key per frame; discard extras so held keys don't pile up
		char Key = _getch();
		while (_kbhit())
		{
			(void)_getch();
		}

		// Direction for this frame (0, 0 = stay)
		int DX = 0;
		int DY = 0;

		switch (Key)
		{
		case 'w':
		case 'W':
			DY = -1;
			break;

		case 's':
		case 'S':
			DY = 1;
			break;

		case 'a':
		case 'A':
			DX = -1;
			break;

		case 'd':
		case 'D':
			DX = 1;
			break;

		case 'q':
		case 'Q':
			bRunning = false;
			break;
		}

		ThePlayer.TryMove(DX, DY, TheLevel);
	}

	return 0;
}