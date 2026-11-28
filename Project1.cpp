#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <limits>
using namespace std;
enum enChoice
{
    Paper = 1,
    Stone = 2,
    Scissors = 3
};
enum enWinner
{
    Player = 1,
    Computer = 2,
    Draw = 3
};

struct stDataRound
{
    short RoundNumber = 0;
    enChoice PlayerChoice;
    enChoice ComputerChoice;
    enWinner Winner;
    string WinnerName = "";
};

struct stGameResult
{
    short GameRounds = 0;
    short PlayerWinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName = "";
};

string Tabs(short NumberOfTabs)
{
    string t = "";
    for (short i = 0; i < NumberOfTabs; i++)
    {
        t += "\t";
    }
    return t;
}

void ResetScreen()
{
#ifdef _WIN32
    system("cls");
    system("color 07");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

short ReadRound()
{
    short NumberRound;
    cout << "Please Enter How Many Rounds (1 to 10) to Play: ";

    while (!(cin >> NumberRound) || (NumberRound < 1 || NumberRound > 10))
    {
        cout << "Invalid input. Please enter a number from 1 to 10: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return NumberRound;
}

enChoice ChoicePlayer()
{
    short Choice;
    cout << "Your Choice: Paper [1], Stone [2], Scissors [3]? ";
    while (!(cin >> Choice) || (Choice < 1 || Choice > 3))
    {
        cout << "Invalid choice. Enter Paper [1], Stone [2], or Scissors [3]: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return static_cast<enChoice>(Choice);
}

enChoice ChoiceComputer()
{
    return static_cast<enChoice>(RandomNumber(1, 3));
}

string ChoiceToString(enChoice Choice)
{
    switch (Choice)
    {
    case enChoice::Paper:
        return "Paper";
    case enChoice::Stone:
        return "Stone";
    case enChoice::Scissors:
        return "Scissors";
    default:
        return "";
    }
}

enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
{
    if (PlayerWinTimes > ComputerWinTimes)
        return enWinner::Player;
    else if (ComputerWinTimes > PlayerWinTimes)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}

string WinnerName(enWinner Winner)
{
    switch (Winner)
    {
    case enWinner::Player:
        return "Player";
    case enWinner::Computer:
        return "Computer";
    default:
        return "No Winner";
    }
}

enWinner HowWinner(enChoice PlayerChoice, enChoice ComputerChoice)
{
    if (PlayerChoice == ComputerChoice)
        return enWinner::Draw;

    if ((PlayerChoice == enChoice::Paper && ComputerChoice == enChoice::Stone) ||
        (PlayerChoice == enChoice::Stone && ComputerChoice == enChoice::Scissors) ||
        (PlayerChoice == enChoice::Scissors && ComputerChoice == enChoice::Paper))
    {
        return enWinner::Player;
    }

    return enWinner::Computer;
}

void ShowGameOverScreen()
{
    cout << Tabs(2) << "____________________________________________\n\n";
    cout << Tabs(2) << "               +++ G a m e  O v e r +++\n";
    cout << Tabs(2) << "____________________________________________\n\n";
}

stGameResult FillGameResults(short HowManyRounds, short PlayerWinTimes, short ComputerWinTimes, short DrawTimes)
{
    stGameResult GameResult;
    GameResult.GameRounds = HowManyRounds;
    GameResult.PlayerWinTimes = PlayerWinTimes;
    GameResult.ComputerWinTimes = ComputerWinTimes;
    GameResult.DrawTimes = DrawTimes;
    GameResult.GameWinner = WhoWonTheGame(PlayerWinTimes, ComputerWinTimes);
    GameResult.WinnerName = WinnerName(GameResult.GameWinner);
    return GameResult;
}

void PrintRoundResults(const stDataRound& DataRound)
{
    cout << "\n____________ Round [" << DataRound.RoundNumber << "] ____________\n\n";
    cout << "Player Choice  : " << ChoiceToString(DataRound.PlayerChoice) << endl;
    cout << "Computer Choice: " << ChoiceToString(DataRound.ComputerChoice) << endl;
    cout << "Round Winner   : [" << DataRound.WinnerName << "]\n";
    cout << "_________________________________________\n\n";
}

void ShowFinalGameResult(const stGameResult& GameResult)
{
    cout << Tabs(2) << "________________ [Game Results] _________________\n\n";
    cout << Tabs(2) << "Game Rounds        : " << GameResult.GameRounds << endl;
    cout << Tabs(2) << "Player Won Times   : " << GameResult.PlayerWinTimes << endl;
    cout << Tabs(2) << "Computer Won Times : " << GameResult.ComputerWinTimes << endl;
    cout << Tabs(2) << "Draw Times         : " << GameResult.DrawTimes << endl;
    cout << Tabs(2) << "Final Winner       : [" << GameResult.WinnerName << "]\n";
    cout << Tabs(2) << "_________________________________________________\n\n";
}

stGameResult PlayGame(short HowManyRounds)
{
    stDataRound DataRound;
    short PlayerWinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

    for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
    {
        cout << "\nRound [" << GameRound << "] begins:\n";
        DataRound.RoundNumber = GameRound;
        DataRound.PlayerChoice = ChoicePlayer();
        DataRound.ComputerChoice = ChoiceComputer();
        DataRound.Winner = HowWinner(DataRound.PlayerChoice, DataRound.ComputerChoice);
        DataRound.WinnerName = WinnerName(DataRound.Winner);

        if (DataRound.Winner == enWinner::Player)
            PlayerWinTimes++;
        else if (DataRound.Winner == enWinner::Computer)
            ComputerWinTimes++;
        else
            DrawTimes++;

        PrintRoundResults(DataRound);
    }

    return FillGameResults(HowManyRounds, PlayerWinTimes, ComputerWinTimes, DrawTimes);
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        ResetScreen();
        stGameResult GameResult = PlayGame(ReadRound());
        ShowGameOverScreen();
        ShowFinalGameResult(GameResult);

        cout << endl << Tabs(2) << "Do you want to play again? (Y/N): ";
        cin >> PlayAgain;
    } while (PlayAgain == 'y' || PlayAgain == 'Y');
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));
    StartGame();
    return 0;
}