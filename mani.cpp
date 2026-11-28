#include <iostream>
#include <limits>
using namespace std;

enum enQuestionsLevel { Easy = 1, Med = 2, Hard = 3, MixLevel = 4 };
enum enQuestionsType { Add = 1, Sub = 2, Mul = 3, Div = 4, MixType = 5 };

short ReadNumberInRange(const string& Message, short From, short To)
{
    short Number;
    cout << Message;
    while (!(cin >> Number) || Number < From || Number > To)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! " << Message;
    }
    return Number;
}

void CheckAnswer(short Number1, short Number2, char Operation)
{
    short UserAnswer;
    cin >> UserAnswer;

    short RightAnswer = 0;
    switch (Operation)
    {
    case '+': RightAnswer = Number1 + Number2; break;
    case '-': RightAnswer = Number1 - Number2; break;
    case '*': RightAnswer = Number1 * Number2; break;
    case '/': RightAnswer = (Number2 != 0) ? (Number1 / Number2) : 0; break;
    }

    if (UserAnswer == RightAnswer)
        cout << "Right Answer :-)\n";
    else
        cout << "Wrong Answer :-( The right answer is: " << RightAnswer << "\n";
}

void PlayGame()
{
    short ManyQuestions = ReadNumberInRange("How many questions do you want to answer (1-10)? ", 1, 10);
    enQuestionsLevel Level = (enQuestionsLevel)ReadNumberInRange("Enter question level [1]Easy, [2]Med, [3]Hard, [4]Mix: ", 1, 4);
    enQuestionsType Type = (enQuestionsType)ReadNumberInRange("Enter question type [1]Add, [2]Sub, [3]Mul, [4]Div, [5]Mix: ", 1, 5);

    short A[4] = {10, 13, 5, 6};
    short B[4] = {3, 2, 3, 6};

    for (short i = 1; i <= ManyQuestions; i++)
    {
        cout << "\nQuestion [" << i << "/" << ManyQuestions << "]:\n";
        short idx = (i - 1) % 4;
        char op = '+';

        if (Type == Add) op = '+';
        else if (Type == Sub) op = '-';
        else if (Type == Mul) op = '*';
        else if (Type == Div) op = '/';

        cout << A[idx] << " " << op << " " << B[idx] << " = ";
        CheckAnswer(A[idx], B[idx], op);
    }
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        PlayGame();
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;
    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
    StartGame();
    return 0;
}