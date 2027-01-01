// Stops Windows.h from defining min/max macros (they break std::max)
#define NOMINMAX
#include <Windows.h>
#include <conio.h>

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <thread>

#include "GameState.h"
#include "Level.h"
#include "Player.h"
#include "Police.h"


bool IsCaught(const Player& ThePlayer, const Police& ThePolice)
{
	return ThePlayer.GetX() == ThePolice.GetX()
		&& ThePlayer.GetY() == ThePolice.GetY();
}

void DrawFrame(const Level& TheLevel, const Player& ThePlayer, const Police& ThePolice,
	int MoneyCollected, int TotalMoney)
{
	// Redraw in place (no flicker)
	COORD TopLeft = { 0, 0 };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), TopLeft);

	TheLevel.Draw(ThePlayer, ThePolice);
	std::cout << "\nPosition: " << ThePlayer.GetX() << ", " << ThePlayer.GetY() << "   \n"
		<< "Police: " << ThePolice.GetX() << ", " << ThePolice.GetY() << "   \n"
		<< "Money: " << MoneyCollected << " / " << TotalMoney << "   \n";

	if (TheLevel.IsSafehouse(ThePlayer.GetX(), ThePlayer.GetY()) && MoneyCollected < TotalMoney)
	{
		std::cout << "You need all the money to escape!    \n";
	}
	else
	{
		std::cout << "                                     \n";
	}
}

int main()
{
	Level TheLevel;
	bool bPlayAgain = true;
	float BestSeconds = 9999;

	// Each pass of this loop is one round
	while (bPlayAgain)
	{
		// Fresh start each round
		system("cls");

		Player ThePlayer(1, 1);
		Police ThePolice(17, 5);
		EGameState State = EGameState::Playing;

		int TotalMoney = 5;
		TheLevel.PlaceMoney(TotalMoney);
		int MoneyCollected = 0;

		auto RoundStart = std::chrono::steady_clock::now();

		int StartStepMs = 400;
		int StepPerCoinMs = 50;
		int MinStepMs = 150;
		int PoliceStepMs = StartStepMs;

		int PlayerStepMs = 120;
		auto LastPlayerMove = std::chrono::steady_clock::now();

		auto LastPoliceMove = std::chrono::steady_clock::now();
		bool bNeedsRedraw = true;

		while (State == EGameState::Playing)
		{
			auto Now = std::chrono::steady_clock::now();

			if (_kbhit())
			{
				char Key = _getch();
				
				// Drop keys that piled up while held down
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

				bool bWantsToMove = (DX != 0 || DY != 0);
				bool bCanMove = Now - LastPlayerMove >= std::chrono::milliseconds(PlayerStepMs);

				if (bWantsToMove && bCanMove)
				{
					ThePlayer.TryMove(DX, DY, TheLevel);
					LastPlayerMove = Now;

					// Walking onto a $ picks it up
					if (TheLevel.IsMoney(ThePlayer.GetX(), ThePlayer.GetY()))
					{
						TheLevel.PickUpMoney(ThePlayer.GetX(), ThePlayer.GetY());
						MoneyCollected++;

						PoliceStepMs = std::max(MinStepMs, StartStepMs - MoneyCollected * StepPerCoinMs);
					}

					// The safehouse only works once all the money is collected
					if (TheLevel.IsSafehouse(ThePlayer.GetX(), ThePlayer.GetY()) && MoneyCollected == TotalMoney)
					{
						State = EGameState::Escaped;
					}
					else if (IsCaught(ThePlayer, ThePolice))
					{
						State = EGameState::Caught;
					}

					bNeedsRedraw = true;
				}
			}

			// Police only move on their own timer if the game's still on
			if (State == EGameState::Playing && Now - LastPoliceMove >= std::chrono::milliseconds(PoliceStepMs))
			{
				ThePolice.ChasePlayer(ThePlayer, TheLevel);

				if (IsCaught(ThePlayer, ThePolice))
				{
					State = EGameState::Caught;
				}

				bNeedsRedraw = true;
				LastPoliceMove = Now;
			}

			// Redraw only if something changed
			if (bNeedsRedraw)
			{
				DrawFrame(TheLevel, ThePlayer, ThePolice, MoneyCollected, TotalMoney);
				bNeedsRedraw = false;
			}

			// Sleep 10 ms so the loop doesn't overload the CPU
			std::this_thread::sleep_for(std::chrono::milliseconds(10));
		}

		auto RoundEnd = std::chrono::steady_clock::now();

		float Seconds = std::chrono::duration<float>(RoundEnd - RoundStart).count();

		DrawFrame(TheLevel, ThePlayer, ThePolice, MoneyCollected, TotalMoney);

		switch (State)
		{
		case EGameState::Caught:
			std::cout << "\nBUSTED! The police caught you!\n";
			break;
		case EGameState::Escaped:
			std::cout << "\nYou made it to the safehouse! You took " 
				<< std::fixed << std::setprecision(1) << Seconds << " seconds\n";
			if (BestSeconds >= Seconds)
			{
				std::cout << "New Best!\n";
				BestSeconds = Seconds;
			}

			std::cout << "Best time: " << std::fixed 
				<< std::setprecision(1) << BestSeconds << " seconds\n";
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

		char Answer;
		do
		{
			Answer = _getch();
		} while (Answer != 'y' && Answer != 'Y' && Answer != 'n' && Answer != 'N');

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
		}
	}

	return 0;
}