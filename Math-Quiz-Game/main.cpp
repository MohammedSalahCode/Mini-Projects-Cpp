#include<cstdlib>
#include <iostream>

using namespace std;

enum enQuestionLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mul = 3, Div = 4, OpMix = 5 };

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enQuestionLevel QuestionLevel;
    enOperationType OperationType;
    int PlayerAnswer = 0;
    int CorrectAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfRightAnswer = 0;
    short NumberOfWrongAnswer = 0;
    bool isPass;
};

int RandomNumber(int From, int To)
{
    //Function to generate a random number
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

int ReadHowManyQuestion()
{
    short Number;
    do
    {
        cout << "How many Question do you want to answer?";
        cin >> Number;

    } while (Number <= 0);

    return Number;
}

int PlayerAnswer()
{
    int Number;
    cin >> Number;
    return Number;
}

enQuestionLevel ReadQuestionLevel()
{
    short Number;
    do
    {
        cout << "Enter Question Level [1]Easy, [2]Med, [3]Hard, [4]Mix ?";
        cin >> Number;

    } while (Number < 1 || Number > 4);

    return (enQuestionLevel)Number;
}

enOperationType ReadOpType()
{
    short Number;
    do
    {
        cout << "Enter Opertion Type [1]Add, [2]Sub, [3]Mul, [4]Div, [5]Mix ?";
        cin >> Number;

    } while (Number < 1 || Number > 5);

    return (enOperationType)Number;
}

string GetFinalResultsText(bool Pass)
{
    if (Pass)
        return "Pass";
    else
        return "Fail";
}

string GetQuestionLevelText(enQuestionLevel QuestionLevel)
{
    string arrLevel[4] = { "Easy Level" , "Med Level" ,"Hard Level" ,"Mix" };
    return arrLevel[QuestionLevel - 1];
}

string GetOpTypeSymbol(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mul:
        return "x";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix";
    }
}

int SimpleCalculator(int Number1, int Number2, enOperationType OperationType)
{
    switch (OperationType)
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

void PrintTheQuestion(stQuizz Quizz, short QuestionNumber)
{
    cout << "\nQuestion [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]\n\n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quizz.QuestionList[QuestionNumber].Number2 << " ";
    cout << GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OperationType) << endl;
    cout << "-----" << endl;
}

void PrintQuizzResults(stQuizz Quizz)
{
    cout << "\n";
    cout << "______________________________\n\n";
    cout << " Final Resutls is " << GetFinalResultsText(Quizz.isPass);
    cout << "\n______________________________\n\n";
    cout << "Number of Questions: " << Quizz.NumberOfQuestions << endl;
    cout << "Questions Level : " << GetQuestionLevelText(Quizz.QuestionsLevel) << endl;
    cout << "OpType : " << GetOpTypeSymbol(Quizz.OpType) << endl;
    cout << "Number of Right Answers: " << Quizz.NumberOfRightAnswer << endl;
    cout << "Number of Wrong Answers: " << Quizz.NumberOfWrongAnswer << endl;
    cout << "______________________________\n";
}

void SetScreenColor(bool Right)
{
    if (Right)
        system("color 2F"); //turn screen to Green
    else
    {
        system("color 4F"); //turn screen to Red
        cout << "\a";
    }
}

void CorrectTheQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{

    if (Quizz.QuestionList[QuestionNumber].CorrectAnswer != Quizz.QuestionList[QuestionNumber].PlayerAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        Quizz.NumberOfWrongAnswer++;
        cout << "Wrong Answer :-( \n";
        cout << "The right answer is: " << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
        cout << "\n";
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswer++;
        cout << "Right Answer :-) \n";
    }

    SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}

void AskAndCorrectQuizzQuestions(stQuizz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);
        Quizz.QuestionList[QuestionNumber].PlayerAnswer = PlayerAnswer();
        CorrectTheQuestionAnswer(Quizz, QuestionNumber);
    }

    Quizz.isPass = (Quizz.NumberOfRightAnswer >= Quizz.NumberOfWrongAnswer);

    SetScreenColor(Quizz.isPass);
}

stQuestion GenerateQuestion(enQuestionLevel QuestionsLevel, enOperationType OperationType)
{
    stQuestion Question;

    if (QuestionsLevel == enQuestionLevel::Mix)
    {
        QuestionsLevel = (enQuestionLevel)RandomNumber(1, 3);
    }

    if (OperationType == enOperationType::OpMix)
    {
        OperationType = (enOperationType)RandomNumber(1, 4);
    }

    Question.OperationType = OperationType;

    switch (QuestionsLevel)
    {
    case enQuestionLevel::EasyLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, OperationType);
        Question.QuestionLevel = QuestionsLevel;
        return Question;

    case enQuestionLevel::MedLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(10, 50);
        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, OperationType);
        Question.QuestionLevel = QuestionsLevel;
        return Question;

    case enQuestionLevel::HardLevel:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(50, 100);
        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, OperationType);
        Question.QuestionLevel = QuestionsLevel;
        return Question;
    }
}

void GenerateQuizzQuestions(stQuizz& Quizz)
{
    for (short Question = 0; Question < Quizz.NumberOfQuestions; Question++)
    {
        Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }
}

void PlayGame()
{
    stQuizz Quizz;

    Quizz.NumberOfQuestions = ReadHowManyQuestion();
    Quizz.QuestionsLevel = ReadQuestionLevel();
    Quizz.OpType = ReadOpType();

    GenerateQuizzQuestions(Quizz);
    AskAndCorrectQuizzQuestions(Quizz);
    PrintQuizzResults(Quizz);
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
        PlayGame();

        cout << "Do you want to play again? Y/N?";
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