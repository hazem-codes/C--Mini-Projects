#include <iostream>
#include "inputsLib.h"
#include "randomLib.h"

using namespace std;

struct stGuessInfo
{
    int GameNumber = 0;
    int PlayerNumber = 0;
    int Attempts = 0;
    bool isCorrect = false;
};

void SetScreenColor(bool isCorrect)
{
    if (isCorrect)
        system("COLOR 27");
    else {
        system("COLOR 47");
        std::cout << "\a";
    }
}

void CheckAndCorrectDirection(stGuessInfo &GuessInfo)
{
    if (GuessInfo.PlayerNumber > GuessInfo.GameNumber)
    {
        cout << "Your Guess is Larger than the number : (\n";
    }
    else if (GuessInfo.PlayerNumber < GuessInfo.GameNumber)
    {
        cout << "Your Guess is Lower than the number : (\n";
    }
    else
    {
        GuessInfo.isCorrect = true;
        cout << "Your Guess is Correct!\n";
    }

    SetScreenColor(GuessInfo.isCorrect);
}

void GameOverScreen(int Attempts)
{
    cout << "\t\t------------------GameOver------------------\n\n";
    cout << "\t\tYou Found The Number after " << Attempts << " attempts!\n";
    cout << "\t\t--------------------------------------------\n\n";
}

void GuessGame()
{
    stGuessInfo GuessInfo;

    GuessInfo.GameNumber = random::GetRandomNumber(1, 10);
    while (GuessInfo.isCorrect == false)
    {
        GuessInfo.PlayerNumber = inputs::ReadNumberInRange("Guess number between 1-10?", 1, 10);
        CheckAndCorrectDirection(GuessInfo);
        GuessInfo.Attempts++;
    }
    GameOverScreen(GuessInfo.Attempts);
    
}

void clearScreen() {

    system("cls");
    system("COLOR 0F");
}

void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        clearScreen();
        GuessGame();
        PlayAgain = inputs::ReadChar("Do you want to play again? [Y]:yes, [N]:No?");


    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
    random::Init();
    StartGame();
    return 0;
}