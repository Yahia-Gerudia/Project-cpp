#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <limits>
using namespace std;
enum enQuestionsLevel
{
    Easy = 1,
    Med = 2,
    Hard = 3,
    MixLevel = 4,
};
enum enQuestionsType
{
    Add = 1,
    Sub = 2,
    Mul = 3,
    Div = 4,
    Mix = 5,
};
struct stResults
{
    short NumberOfQuestion = 0;
    enQuestionsLevel QuestionsLevel;
    enQuestionsType QuestionsType;
    short NumberOfRightAnswers = 0;
    short NumberOfWrongAnswers = 0;
};
short HowManyQuestion()
{
    short NumberQuestion;
    cout << "How Many Question do you want to answer ?";
    while (!(cin >> NumberQuestion) || (NumberQuestion < 1 || NumberQuestion > 10))
    {
        cout << "Not Correct Number Of Question ,Plase Enter How Many Question do you want to answer?";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return NumberQuestion;
}
enQuestionsLevel ReadQuestionsLevel()
{
    short QuestionLevel;
    cout << "Enter Question  Level [1]Easy,[2]Med,[3]Hard,[4]MaxLevel ?";
    while (!(cin >> QuestionLevel) || (QuestionLevel < 1 || QuestionLevel > 4))
    {
        cout << "Not Correct Number Of Question ,Plase Enter How Many Question do you want to answer?";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return enQuestionsLevel(QuestionLevel);
}
enQuestionsType ReadQuestionType()
{
    short QuestionType;
    cout << "Enter Operation Type [1] Add, [2]Sub,[3]Mul,[4]Div,[5]Mix ? ";
    while (!(cin >> QuestionType) || (QuestionType < 1 || QuestionType > 5))
    {
        cout << "Not Correct Number Of Question ,Plase Enter How Many Question do you want to answer?";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return enQuestionsType(QuestionType);
}
void ResetScreen()
{
    system("cls");
    system("color 0F");
}
int CalculatRightAnswer(short Number1, short Number2, char operation)
{
    int RightAnswer;
    switch (operation)
    {
    case '+':
    {
        RightAnswer = Number1 + Number2;
        break;
    }
    case '-':
    {
        RightAnswer = Number1 - Number2;
        break;
    }
    case '*':
    {
        RightAnswer = Number1 * Number2;
        break;
    }
    case '/':
    {
        RightAnswer = Number1 / Number2;
        break;
    }
    }
    return RightAnswer;
}
void CheckAnswer(int Number1, int Number2, char opertion, stResults &Result)
{
    short UserAnswer;
    while (!(cin >> UserAnswer))
    {
        cout << "Answer is not valid! Please enter an integer answer: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    int RightAnswer = CalculatRightAnswer(Number1, Number2, opertion);

    if (RightAnswer == UserAnswer)
    {
        cout << "Right Answer :-)\n";
        system("color 2f");
        Result.NumberOfRightAnswers++;
    }
    else
    {
        cout << "wrong Answer:-("
             << "\n The right answer is : " << RightAnswer << endl;
        system("color 4f");
        Result.NumberOfWrongAnswers++;
    }
}
int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

char GetOperationChar(enQuestionsType QuestionType)
{
    if (QuestionType == enQuestionsType::Mix)
    {
        char arr[4] = {'+', '-', '*', '/'};
        return arr[RandomNumber(1, 4) - 1];
    }
    else if (QuestionType == enQuestionsType::Add)
        return '+';
    else if (QuestionType == enQuestionsType::Sub)
        return '-';
    else if (QuestionType == enQuestionsType::Mul)
        return '*';
    else
        return '/';
}
void generateNumberByLevel(enQuestionsLevel Level, char op, int &Number1, int &Number2)
{
    if (Level == enQuestionsLevel::MixLevel)
        Level = (enQuestionsLevel)RandomNumber(1, 3);
    int From = 1, To = 10;
    if (Level == enQuestionsLevel::Med)
    {
        From = 10;
        To = 50;
    }
    if (Level == enQuestionsLevel::Hard)
    {
        From = 50;
        To = 100;
    }
    Number1 = RandomNumber(From, To);
    Number2 = RandomNumber(From, To);
    if (op == '/')
    {
        if (Number2 == 0)
            Number2 = 1;
        Number1 = Number2 * RandomNumber(1, 10);
    }
}
void StartPlayGame(short ManyQuestion, enQuestionsLevel QuestionLevel, enQuestionsType QuestionsType, stResults &Result)
{

    for (short i = 1; i <= ManyQuestion; i++)
    {
        char op = GetOperationChar(QuestionsType);

        int Number1 = 0, Number2 = 0;
        generateNumberByLevel(QuestionLevel, op, Number1, Number2);
        cout << "\nQuestion [" << i << "/" << ManyQuestion << "]:\n";
        cout << Number1 << " " << op << " " << Number2 << " = ";
        CheckAnswer(Number1, Number2, op, Result);
    }
}
void ShowGameOverScreen(stResults Results)
{
    bool IsPass = Results.NumberOfRightAnswers >= Results.NumberOfWrongAnswers;
    cout << "\n\t" << "____________________________________________\n\n";
    if (IsPass)
        cout << "\t" << "            Final Results is PASS :-)\n";
    else
        cout << "\t" << "            Final Results is FAIl:-(\n";
    cout << "\t" << "____________________________________________\n\n";
}
string converReadQuestionLevelToString(short QuestionsLevel)
{
    if (QuestionsLevel == enQuestionsLevel::Easy)
        return "Easy";
    else if (QuestionsLevel == enQuestionsLevel::Hard)
        return "Hard";
    else if (QuestionsLevel == enQuestionsLevel::Med)
        return "Med";
    return "MixLevel";
}
string converReadQuestionTypeToString(short QuestionsType)
{
    if (QuestionsType == enQuestionsType::Add)
        return "Add";
    else if (QuestionsType == enQuestionsType::Div)
        return "Div";
    else if (QuestionsType == enQuestionsType::Mix)
        return "Mix";
    else if (QuestionsType == enQuestionsType::Mul)
        return "Mul";
    return "Mix";
}
void ShowFinallGameResult(stResults Results)
{

    ShowGameOverScreen(Results);
    cout << "Number of Questions   :" << Results.NumberOfQuestion << endl;
    cout << "Question Level        :" << converReadQuestionLevelToString(Results.QuestionsLevel) << endl;
    cout << "Question Types        :" << converReadQuestionTypeToString(Results.QuestionsType) << endl;
    cout << "Number of Right Answer:" << Results.NumberOfRightAnswers << endl;
    cout << "Number of Wrong Answer:" << Results.NumberOfWrongAnswers << endl;
}

void Question()
{
    stResults Result;
    Result.NumberOfQuestion = HowManyQuestion();
    Result.QuestionsLevel = ReadQuestionsLevel();
    Result.QuestionsType = ReadQuestionType();
    StartPlayGame(Result.NumberOfQuestion, Result.QuestionsLevel, Result.QuestionsType, Result);
    ShowFinallGameResult(Result);
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        ResetScreen();
        Question();
        cout << endl
             << "Do you want to play again? (Y/N): ";
        while (!(cin >> PlayAgain) || (PlayAgain != 'y' && PlayAgain != 'Y'))
        {
            cout << "Input is Not Valid, Do You Want to Play again ? Plaese Enter( y OR Y):";
            cin.clear();
            cin.ignore(1000, '\n');
        }

    } while (PlayAgain == 'y' || PlayAgain == 'Y');
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();
}
