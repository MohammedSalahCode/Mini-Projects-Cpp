#include <iostream>
#include <cstdlib>

using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct strRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner RoundWinner;
};

struct strGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
};

int RandomNumber(int From, int To)
{
	//Function to generate a random number
	int randNum = rand() % (To - From + 1) + From;
	return randNum;
}

strGameResults FillGameResults(short HowManyRound, short Player1WinTimes, short ComputerWinTimes, short DrawTimes)
{
	strGameResults GameResults;

	GameResults.GameRounds = HowManyRound;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.ComputerWinTimes = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;

	// Who won the game
	if (Player1WinTimes > ComputerWinTimes)
		GameResults.GameWinner = enWinner::Player1;
	else if (ComputerWinTimes > Player1WinTimes)
		GameResults.GameWinner = enWinner::Computer;
	else
		GameResults.GameWinner = enWinner::Draw;


	return GameResults;
}

enGameChoice ReadPlayer1Choice()
{
	short Choice;
	do
	{
		cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors ? ";
		cin >> Choice;

	} while (Choice < 1 || Choice > 3);

	return (enGameChoice)Choice;
}

enGameChoice GetComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}

enWinner WhoWonTheRound(strRoundInfo RoundInfo)
{
	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
	{
		return enWinner::Draw;
	}

	switch (RoundInfo.Player1Choice)
	{
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
		{
			return enWinner::Computer;
		}
		break;
	}

	//if you reach here then player1 is the round winner.
	return enWinner::Player1;
}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F"); //turn screen to Green
		break;
	case enWinner::Computer:
		system("color 4F"); //turn screen to Red
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6F"); //turn screen to Yellow
		break;
	default:
		break;
	}
}

void PrintRoundResults(strRoundInfo RoundInfo)
{
	string arrGameChoice[3] = { "Stone","Paper","Scissors" };
	string arrRoundWinnerName[3] = { "Player1","Computer","No Winner" };

	cout << "\n____________Round [" << RoundInfo.RoundNumber << "]____________\n\n";

	cout << "Player1 Choice : " << arrGameChoice[RoundInfo.Player1Choice - 1] << endl;
	cout << "Computer Choice: " << arrGameChoice[RoundInfo.ComputerChoice - 1] << endl;
	cout << "Round Winner   : [" << arrRoundWinnerName[RoundInfo.RoundWinner - 1] << "]\n";
	cout << "__________________________________\n" << endl;

	SetWinnerScreenColor(RoundInfo.RoundWinner);
}

int ReadHowManyRound()
{
	int Number;
	do
	{
		cout << "How Many Rounds 1 to 10 ?";
		cin >> Number;

	} while (Number < 1 || Number > 10);

	return Number;
}

strGameResults PlayGame(int HowManyRound)
{
	strRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRound; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begin:\n";

		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.RoundWinner = WhoWonTheRound(RoundInfo);

		//increse Win/Draw counter
		if (RoundInfo.RoundWinner == enWinner::Player1)
			Player1WinTimes++;
		else if (RoundInfo.RoundWinner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;

		PrintRoundResults(RoundInfo);
	}

	return FillGameResults(HowManyRound, Player1WinTimes, ComputerWinTimes, DrawTimes);
}

void ShowGameOverScreen()
{
	cout << "\t\t__________________________________________________________\n\n";
	cout << "\t\t\t\t+++ G a m e  O v e r +++ \n";
	cout << "\t\t__________________________________________________________\n\n";
}

void ShowFinalGameResults(strGameResults GameResults)
{
	string arrRoundWinnerName[3] = { "Player1","Computer","No Winner" };

	cout << "\t\t______________________[Game Results]______________________\n\n";
	cout << "\t\tGame Rounds : " << GameResults.GameRounds << endl;
	cout << "\t\tPlayer1 won times : " << GameResults.Player1WinTimes << endl;
	cout << "\t\tComputer won times : " << GameResults.ComputerWinTimes << endl;
	cout << "\t\tDraw times : " << GameResults.DrawTimes << endl;
	cout << "\t\tFinal Winner : " << arrRoundWinnerName[GameResults.GameWinner - 1] << endl;
	cout << "\t\t___________________________________________________________\n\n";

	SetWinnerScreenColor(GameResults.GameWinner);
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		strGameResults GameResults = PlayGame(ReadHowManyRound());
		ShowGameOverScreen();
		ShowFinalGameResults(GameResults);
		cout << "\t\tDo you want to play again ? Y/N?";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
	//Seeds the random number generator in C++, called only once
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}