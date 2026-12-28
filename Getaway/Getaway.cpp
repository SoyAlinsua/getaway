#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <Windows.h>
#include "Level.h"
#include "Player.h"
#include "Police.h"
#include "GameState.h"

bool IsCaught(const Player& ThePlayer, const Police& ThePolice)
{
	return ThePlayer.GetX() == ThePolice.GetX()
		&& ThePlayer.GetY() == ThePolice.GetY();
}

void DrawFrame(const Level& TheLevel, const Player& ThePlayer, const Police& ThePolice)
{
	// Redraw in place (no flicker)
	COORD TopLeft = { 0, 0 };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), TopLeft);

	TheLevel.Draw(ThePlayer, ThePolice);
	std::cout << "\nPosition: " << ThePlayer.GetX() << ", " << ThePlayer.GetY() << "   \n"
		<< "Police: " << ThePolice.GetX() << ", " << ThePolice.GetY() << "   \n";
}

int main()
{
	Level TheLevel;
	bool bPlayAgain = true;

	// Each pass of this loop is one round
	while (bPlayAgain)
	{
		// Fresh start each round
		system("cls");

		Player ThePlayer(1, 1);
		Police ThePolice(17, 5);
		EGameState State = EGameState::Playing;

		while (State == EGameState::Playing)
		{
			DrawFrame(TheLevel, ThePlayer, ThePolice);

			// One key per frame; discard extras so held keys don't pile up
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
				State = EGameState::Quit;
				break;
			}

			ThePlayer.TryMove(DX, DY, TheLevel);

			if (TheLevel.IsSafehouse(ThePlayer.GetX(), ThePlayer.GetY()))
			{
				State = EGameState::Escaped;
			}
			else if (IsCaught(ThePlayer, ThePolice))
			{
				State = EGameState::Caught;
			}

			// Police move only if the game is still on
			if (State == EGameState::Playing)
			{
				ThePolice.ChasePlayer(ThePlayer, TheLevel);

				if (IsCaught(ThePlayer, ThePolice))
				{
					State = EGameState::Caught;
				}
			}
		}

		DrawFrame(TheLevel, ThePlayer, ThePolice);

		switch (State)
		{
		case EGameState::Caught:
			std::cout << "\nBUSTED! The police caught you!\n";
			break;
		case EGameState::Escaped:
			std::cout << "\nYou made it to the safehouse!\n";
			break;
		case EGameState::Quit:
			std::cout << "\nYou gave up!\n";
			break;
		}

		while (_kbhit())
		{
			(void)_getch();
		}

		std::cout << "Play again? (Y/N) ";

		char Answer = _getch();

		switch (Answer)
		{
		case 'y':
		case 'Y':
			bPlayAgain = true;
			break;
		case 'n':
		case 'N':
			bPlayAgain = false;
			break;
		default:
			bPlayAgain = false;
			break;
		}
	}

	return 0;
}