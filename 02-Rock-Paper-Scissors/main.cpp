#include <iostream>
#include <string>
#include <cstdlib>    
#include <ctime> 
using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3};

enum enWinner {Player1 = 1 , Computer = 2, Draw = 3};

struct stRoundInfo
{
    short RoundNumber = 0;
    enGameChoice PlayerChoice;
    enGameChoice ComputerChoice;
    enWinner RoundWinner;
    string WinnerName = "";
};

struct stGameInfo
{
    short GameRounds = 0;
    short PlayerWinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName = "";

};

short HowManyRoundsToPlay()
{
    short Rounds = 1;

    do
    {
        cout << "How many Rounds you want to play? ";
        cin >> Rounds;
    } while (Rounds <= 1 && Rounds >= 10);

    return Rounds;
}

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;

    return randNum;
}

void ChangeScreenColor(enWinner Winner)
{
    switch (Winner)
    {
    case enWinner::Player1:
        system("COLOR 27");
        break;
    case enWinner::Computer:
        system("COLOR 47");
        std::cout << "\a";
        break;
    case enWinner::Draw:
        system("COLOR 67");
        break;
    }


}

enGameChoice ReadPlayerChoice()
{
    short Choice = 1;

    do
    {
        cout << "Your Choice: [1]:Stone , [2]:Paper, [3]:Scissors ?" << endl;
        cin >> Choice; 
    } while (Choice < 1 || Choice > 3);

    return (enGameChoice)Choice;
}

enGameChoice GetComputerChoice()
{
    return (enGameChoice)RandomNumber(1, 3);
}

string ChoiceName(enGameChoice Choice)
{
    string arrChoice[3] = { "Stone", "Paper", "Scissors" };
    return arrChoice[Choice - 1];
}

string WinnerName(enWinner Winner)
{
    string arrWinnerName[3] = {"Player","Computer","No Winner"};
    return arrWinnerName[Winner - 1];
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
    if (RoundInfo.PlayerChoice == RoundInfo.ComputerChoice)
        return enWinner::Draw;

    switch (RoundInfo.PlayerChoice)
    {
    case enGameChoice::Paper:
    {
        if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
            return enWinner::Computer;
        break;
    }
    case enGameChoice::Stone:
    {
        if (RoundInfo.ComputerChoice == enGameChoice::Paper)
            return enWinner::Computer;
        break;
    }
    case enGameChoice::Scissors:
    {
        if (RoundInfo.ComputerChoice == enGameChoice::Stone)
            return enWinner::Computer;
        break;
    }
    }
    return enWinner::Player1;
}

enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
{
    if (PlayerWinTimes > ComputerWinTimes)
        return enWinner::Player1;
    if (PlayerWinTimes < ComputerWinTimes)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}

stGameInfo FillGameInfo(short HowManyRounds, short PlayerWinTimes, short ComputerWinTimes, short DrawTimes)
{
    stGameInfo GameInfo;
    GameInfo.GameRounds = HowManyRounds;
    GameInfo.ComputerWinTimes = ComputerWinTimes;
    GameInfo.PlayerWinTimes = PlayerWinTimes;
    GameInfo.DrawTimes = DrawTimes;
    GameInfo.GameWinner = WhoWonTheGame(PlayerWinTimes, ComputerWinTimes);
    GameInfo.WinnerName = WinnerName(GameInfo.GameWinner);

    return GameInfo;
}

string Tabs(short NumberOfTabs)
{
    string t = "";

    for (int i = 0; i < NumberOfTabs; i++)
    {
        t = t + "\t";
        cout << t;
    }
    return t;
}

void PrintGameOverScreen()
{
    cout << Tabs(2) << "------------------------------\n\n";
    cout << Tabs(2) << "       +++Game Over+++\n\n";
    cout << Tabs(2) << "------------------------------\n\n";
}

void PrintRoundResults(stRoundInfo RoundInfo)
{
    cout << "------------- Round [" << RoundInfo.RoundNumber << "] ------------\n\n";
    cout << "Player Choice: " << ChoiceName(RoundInfo.PlayerChoice) << endl;
    cout << "Computer Coice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner: " << RoundInfo.WinnerName << endl;

    cout << "-------------------------------------\n\n";

    ChangeScreenColor(RoundInfo.RoundWinner);
}

void PrintGameResults(stGameInfo GameInfo)
{
    cout << Tabs(2) << "Game Rounds      : " << GameInfo.GameRounds << endl;
    cout << Tabs(2) << "Player Wins      : " << GameInfo.PlayerWinTimes << endl;
    cout << Tabs(2) << "Computer Wins    : " << GameInfo.ComputerWinTimes << endl;
    cout << Tabs(2) << "Draw Times       : " << GameInfo.DrawTimes << endl;
    cout << Tabs(2) << "Game Winner      : " << GameInfo.WinnerName << endl;
    cout << Tabs(2) << "------------------------------\n\n";

    ChangeScreenColor(GameInfo.GameWinner);

}

void clearScreen() {
    
    system("cls");
    system("COLOR 0F");
}

stGameInfo PlayGame(short HowManyRounds)
{
    stRoundInfo RoundInfo;
    short ComputerWinTimes = 0, Player1WinTimes = 0, DrawTimes = 0;

    for (short GameRounds = 1; GameRounds <= HowManyRounds; GameRounds++)
    {
        cout << "------------ Round [" << GameRounds << "] begin's -------------\n\n";
        RoundInfo.RoundNumber = GameRounds;
        RoundInfo.PlayerChoice = ReadPlayerChoice();
        RoundInfo.ComputerChoice = GetComputerChoice();
        RoundInfo.RoundWinner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.RoundWinner);

        if (RoundInfo.RoundWinner == enWinner::Player1)
            Player1WinTimes++;
        else if (RoundInfo.RoundWinner == enWinner::Computer)
            ComputerWinTimes++;
        else
            DrawTimes++;

        PrintRoundResults(RoundInfo);
    }

    return FillGameInfo(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);
}

void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        clearScreen();
        stGameInfo GameInfo = PlayGame(HowManyRoundsToPlay());
        PrintGameOverScreen();
        PrintGameResults(GameInfo);

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();
    return 0;
}
