#include <iostream>
#include <time.h>
#include <cmath>
#include <Windows.h>

using namespace std;

enum enOperationType { Add = 1, Sub = 2, Mult = 3, Dev = 4, Mix = 5 };

enum enQuestionsLevel { Easy = 1, Med = 2, Hard = 3, OpMix = 4 };

struct stQuestion
{
	int Number1 = 0;
	int Number2 = 0;
	enOperationType OperationType;
	enQuestionsLevel QuestionLevel;
	int CorrectAnswer = 0;
	int PlayerAnswer = 0;
	bool AnswerResult = false;
};

struct stQuizz
{
	stQuestion QuestionList[100];
	short NumberOfQuestion = 0;
	enQuestionsLevel QuestionLevel;
	enOperationType OprationType;
	short NumberOfCorrectAnswers = 0;
	short NumberOfWrongAnswer = 0;
	bool IsPass = false;
};

int RandomNumber(int Min, int Max)
{
	return rand() % (Max - Min + 1) + Min;
}

short ReadHowMenyQuestion()
{
	int NumberOfQuestions = 0;
	do
	{
		cout << "Enter How meny questions : ";
		cin >> NumberOfQuestions;

	} while (NumberOfQuestions < 1 || NumberOfQuestions>10);
	return NumberOfQuestions;
}

int ReadPlayAnswer()
{
	int Answer = 0;
	cout << "Answer : ";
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
	case enOperationType::Mult:
		return Number1 * Number2;
	case enOperationType::Dev:
		return Number1 / Number2;
	default:
		return Number1 + Number2;
	}
}

enQuestionsLevel ReadQuestionLevel()
{
	int NumberOfLevel = 0;
	do
	{
		cout << "\nEnter the level of Question ( [1] Easy [2] Med [3] Hard [4] Mix ) : ";
		cin >> NumberOfLevel;
	} while (NumberOfLevel<0||NumberOfLevel>4);
	return (enQuestionsLevel)NumberOfLevel;
}

enOperationType ReadOperationType()
{
	short OpType = 0;
	do 
	{
	
		cout << "\nEnter a operation type [1]Add [2]Sub [3]Mult [4]Dev [5]Mix : ";
		cin >> OpType;
	} while (OpType < 1 || OpType>5);
	return (enOperationType)OpType;
}

char GetOpTypeSympol(enOperationType OpType)
{
	switch (OpType)
	{
	case enOperationType::Add:
		return '+';
	case enOperationType::Sub:
		return '-';
	case enOperationType::Mult:
		return '*';
	case enOperationType::Dev:
		return '/';
	default:
		return '+';
	}
}


void PrintQuestions(stQuizz Quizz, short NumberOfQuestion)
{
	cout << "\n";
	cout << "Question [ " << NumberOfQuestion + 1 << " / " << Quizz.NumberOfQuestion << " ] \n\n";
	cout << Quizz.QuestionList[NumberOfQuestion].Number1 << endl;
	cout << Quizz.QuestionList[NumberOfQuestion].Number2 << " ";
	cout << GetOpTypeSympol(Quizz.QuestionList[NumberOfQuestion].OperationType);
	cout << "\n _____________" << endl;
}
enOperationType GetRandomOprationType()
{
	int Op = RandomNumber(1, 4);
	return(enOperationType)Op;
}

void SetScreenColor(bool AnswerResult)
{
	if (AnswerResult)
	{
		system("color 2F");
	}
	else
	{
		system("color 4F");
	}
}

void CorrectTheQuestionAnswer(stQuizz& Quizz, short NumberOfQuestion)
{
	if (Quizz.QuestionList[NumberOfQuestion].PlayerAnswer != Quizz.QuestionList[NumberOfQuestion].CorrectAnswer)
	{
		Quizz.QuestionList[NumberOfQuestion].AnswerResult = false;
		Quizz.NumberOfWrongAnswer++;
		cout << "Worng answer :-( \n";
		cout << "The right answer is : ";
		cout << Quizz.QuestionList[NumberOfQuestion].CorrectAnswer << "\n";
	}
	else
	{
		Quizz.QuestionList[NumberOfQuestion].AnswerResult = true;
		Quizz.NumberOfCorrectAnswers++;
		cout << "Right Answer :-) \n";

	}
	cout << endl;
	SetScreenColor(Quizz.QuestionList[NumberOfQuestion].AnswerResult);
}

void AskAndCorrectQuestionListAnswer(stQuizz& Quizz)
{
	for (short QuestionNumber=0; QuestionNumber < Quizz.NumberOfQuestion; QuestionNumber++)
	{
		PrintQuestions(Quizz, QuestionNumber);

		Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadPlayAnswer();

		CorrectTheQuestionAnswer(Quizz, QuestionNumber);

	}
	Quizz.IsPass = (Quizz.NumberOfCorrectAnswers >= Quizz.NumberOfWrongAnswer);
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType OpType)
{
	stQuestion Question;

	if (QuestionLevel == enQuestionsLevel::OpMix)
	{
		QuestionLevel = (enQuestionsLevel)RandomNumber(1, 3);
	}
	if (OpType == enOperationType::Mix)
	{
		OpType = GetRandomOprationType();
	}
	Question.OperationType = OpType;

	switch (QuestionLevel)
	{
	case enQuestionsLevel::Easy:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;

	case enQuestionsLevel::Med:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;

	case enQuestionsLevel::Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;
	}
	return Question;

}

void GenerateQuizzQuestions(stQuizz& Quizz)
{

	for (short Question = 0; Question < Quizz.NumberOfQuestion; Question++)
	{
		Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionLevel, Quizz.OprationType);
	}

}

string GetFinallResultText(bool IsPass)
{
	if (IsPass)
		return "Pass :-) ";
	else
		return "Fail :-( ";
}

string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
	string QuestionList[4] = { "Easy", "Med", "Hard", "OpMix" };
	return QuestionList[QuestionLevel - 1];
}

string GetOpTypeText(enOperationType OpType)
{
	string QuestionList[5] = {"Add", "Sub", " Mult", "Dev", "Mix"};
	return QuestionList[OpType - 1];
}

void PrintQuizzResult(stQuizz Quizz)
{
	cout << endl;
	cout << "-------------------------\n\n";
	cout << "Final Result is " << GetFinallResultText(Quizz.IsPass) << endl;
	cout << "-------------------------\n\n";
	cout << "Number of Questions : " << Quizz.NumberOfQuestion << endl;
	cout << "Questions Level : " << GetQuestionLevelText(Quizz.QuestionLevel) << endl;
	cout << "OpType : " << GetOpTypeText(Quizz.OprationType) << endl;
	cout << "Number of right answer : " << Quizz.NumberOfCorrectAnswers << endl;
	cout << "Number of worng answer : " << Quizz.NumberOfWrongAnswer << endl;
	cout << "-------------------------\n\n";
}

void PlayMathGame()
{
	stQuizz Quizz;
	Quizz.NumberOfQuestion = ReadHowMenyQuestion();
	Quizz.QuestionLevel = ReadQuestionLevel();
	Quizz.OprationType = ReadOperationType();
	
	GenerateQuizzQuestions(Quizz);
	AskAndCorrectQuestionListAnswer(Quizz);

	PrintQuizzResult(Quizz);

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
		PlayMathGame();
		cout << endl << "Do you want to play again ? (Y / N) : ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
	
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}
