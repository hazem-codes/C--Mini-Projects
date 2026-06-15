#include <iostream>
#include <string>
#include <ctime>
using namespace std;

enum enQuestionLevel { Easy = 1, Med = 2, Hard = 3, MixLevel = 4 };

enum enOperationType { Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5 };

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions = 0;
    enQuestionLevel QuestionLevel;
    enOperationType OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool isPass = false;
};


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

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;

    return randNum;
}

void SetScreenColor(bool Pass)
{
    switch (Pass)
    {
    case true:
        system("COLOR 27");
        break;
    case false:
        system("COLOR 47");
        std::cout << "\a";
        break;
    }


}

short ReadHowManyQuestions()
{
    short Questions = 1;

    do
    {
        cout << "How many Questions you want to asnwer? ";
        cin >> Questions;
    } while (Questions < 1 || Questions > 10);

    return Questions;
}

enQuestionLevel ReadQuestionLevel()
{
    short QuestionLevel = 0;
    do
    {
        cout << "Enter Question Level [1] Easy, [2] Med, [3] Hard, [4] Mix? ";
        cin >> QuestionLevel;
    } while (QuestionLevel < 1 || QuestionLevel > 4);

    return (enQuestionLevel)QuestionLevel;
}

enOperationType ReadOpType()
{
    short OpType;

    do
    {
        cout << "Enter Op Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix? ";
        cin >> OpType;

    } while (OpType < 1 || OpType > 5);

    return enOperationType(OpType);
}

string GetOpTypeSymbol(enOperationType OpType)
{
    string arrOpType[5] = { "+", "-", "*", "/", "Mix" };
    return arrOpType[OpType - 1];
}

string GetQuestionLevelText(enQuestionLevel QuestionLevel)
{
    string arrQuestionLevel[4] = { "Easy","Med","Hard", "Mix" };
    return arrQuestionLevel[QuestionLevel - 1];
}

string GetPassOrFailText(bool Pass)
{
    switch (Pass)
    {
    case true:
        return "Pass : )";
    case false:
        return "Fail : (";
    }
}

enOperationType GetRandomOperationType()
{
    return (enOperationType)RandomNumber(1, 4);
}

int ReadQuestionAnswer()
{
    int Answer;
    cin >> Answer;
    return Answer;
}

int SimpleCalculator(int Number1, int Number2, enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mul:
        return Number1 * Number2;
    case enOperationType::Div:
        return Number1 / Number2; 
    default:
        return Number1 + Number2;
    }
}

stQuestion GenerateQuestion(enQuestionLevel QuestionLevel, enOperationType OpType)
{
    stQuestion Question;
    if (QuestionLevel == enQuestionLevel::MixLevel)
        QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);

    if (OpType == enOperationType::MixOp)
        OpType = GetRandomOperationType();

    Question.OperationType = OpType;
    Question.QuestionLevel = QuestionLevel;

    switch (QuestionLevel)
    {
    case enQuestionLevel::Easy:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        return Question;

    case enQuestionLevel::Med:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);
        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        return Question;

    case enQuestionLevel::Hard:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);
        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        return Question;
    }
    return Question;
}

void GenerateQuizzQuestions(stQuizz &Quiz)
{
    for (short Question = 0; Question < Quiz.NumberOfQuestions; Question++)
    {
        Quiz.QuestionList[Question] = GenerateQuestion(Quiz.QuestionLevel, Quiz.OpType);
    }
}

void PrintTheQuestion(stQuizz Quiz, short QuestionNumber)
{
    cout << "\n";
    cout << "Question [" << QuestionNumber << "/" << Quiz.NumberOfQuestions << "]" << endl;
    cout << Quiz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quiz.QuestionList[QuestionNumber].Number2 << " ";
    cout << GetOpTypeSymbol(Quiz.QuestionList[QuestionNumber].OperationType);
    cout << "\n________" << endl;
}

void CorrectTheQuestionAnswer(stQuizz& Quiz, short QuestionNumber)
{
    if (Quiz.QuestionList[QuestionNumber].PlayerAnswer != Quiz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quiz.QuestionList[QuestionNumber].AnswerResult = false;
        Quiz.NumberOfWrongAnswers++;

        cout << "Wrong Answer : (\n";
        cout << "The Right Answer is : ";
        cout << Quiz.QuestionList[QuestionNumber].CorrectAnswer << endl;
    }
    else
    {
        Quiz.QuestionList[QuestionNumber].AnswerResult = true;
        Quiz.NumberOfRightAnswers++;

        cout << "Right Answer :)\n";

    }
    cout << endl;

    SetScreenColor(Quiz.QuestionList[QuestionNumber].AnswerResult);

}

void AskAndCorrectQuestionListAnswers(stQuizz& Quiz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quiz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quiz, QuestionNumber);
        Quiz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();
        CorrectTheQuestionAnswer(Quiz, QuestionNumber);
    }
    Quiz.isPass = (Quiz.NumberOfRightAnswers >= Quiz.NumberOfWrongAnswers);
}

void PrintQuizzResults(stQuizz Quiz)
{
    cout << Tabs(2) << "------------------------------\n\n";
    cout << Tabs(2) << "       Final Result is " << GetPassOrFailText(Quiz.isPass) << "\n\n";
    cout << Tabs(2) << "------------------------------\n\n";

    cout << Tabs(2) << "Number Of Questions     : " << Quiz.NumberOfQuestions << endl;
    cout << Tabs(2) << "Question Level          : " << GetQuestionLevelText(Quiz.QuestionLevel) << endl;
    cout << Tabs(2) << "OpType                  : " << GetOpTypeSymbol(Quiz.OpType) << endl;
    cout << Tabs(2) << "Number Of Right Answers : " << Quiz.NumberOfRightAnswers << endl;
    cout << Tabs(2) << "Number Of Wrong Answers : " << Quiz.NumberOfWrongAnswers << endl;
    cout << Tabs(2) << "------------------------------\n\n";

    SetScreenColor(Quiz.isPass);
}

void clearScreen() {

    system("cls");
    system("COLOR 0F");
}

void PlayMathGame()
{
    stQuizz Quiz;
    Quiz.NumberOfQuestions = ReadHowManyQuestions();
    Quiz.QuestionLevel = ReadQuestionLevel();
    Quiz.OpType = ReadOpType();

    GenerateQuizzQuestions(Quiz);
    AskAndCorrectQuestionListAnswers(Quiz);
    PrintQuizzResults(Quiz);
}

void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        clearScreen();
        PlayMathGame();
        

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
