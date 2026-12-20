#include<iostream>
#include<cmath>
#include<string>

using namespace std;


enum enQuestionLevel { easy = 1, middle = 2, Hard = 3, Mix = 4 };
enum enOperationType { Add = 1, Minus = 2, Multi = 3, divi = 4, MixOP = 5 };

int RandomNumber(int From, int To)
{
	return rand() % (To - From + 1) + From;
}

struct strQuestion
{
	short Number1 = 0;
	short Number2 = 0;
	enOperationType OperationType;
	enQuestionLevel QuestionLevel;
	int TheRightAnswer;
	int PlayerAnswer;
	bool TheAnswer = false;
};

struct strQuizz
{
	strQuestion QuestionsList[100];
	int NumberOFQuestions;
	enQuestionLevel QuestionLevel;
	enOperationType OperationType;
	int NumberOFCorrectAnswer = 0;
	int NumberOFWRongAnswer = 0;

	bool ispass = false;
};


int HowManyQuestionsYouWant()
{
	int NumOF_Questions;
	do
	{
		cout << "HowManyQuestions You Want ? \n";
		cin >> NumOF_Questions;
		return NumOF_Questions;
	} while (NumOF_Questions < 1);
}


int RnadomNumber(int From, int To)
{
	return (rand() % (To - From + 1) + From);
}

enQuestionLevel ReadLevelQuestion()
{
	int Q_Level;
	do
	{
		cout << "Enter question level [1] Easy , [2] Mid , [3] Hard , [4] Mix ? \n";
		cin >> Q_Level;
		return (enQuestionLevel)Q_Level;
	} while (Q_Level > 4 || Q_Level < 1);
}

enOperationType ReadOperationType()
{
	int Q_OperationType;
	do
	{
		cout << "Enter Operation Type [1] Add , [2] sub , [3] Mult , [4] div , [5] Mix ? \n";
		cin >> Q_OperationType;
		return (enOperationType)Q_OperationType;
	} while (Q_OperationType > 5 || Q_OperationType < 1);

}


int SimpleCalculate(int Number1, int Number2, enOperationType Operation)
{
	switch (Operation)
	{
	case enOperationType::Add:
		return Number1 + Number2;
		break;

	case enOperationType::Minus:
		return Number1 - Number2;
		break;

	case enOperationType::divi:
		return Number1 / Number2;
		break;

	case enOperationType::Multi:
		return Number1 * Number2;
		break;
	default:
		return Number1 + Number2;
	}
}

void GetOperationType(enOperationType Operation)
{
	switch (Operation)
	{
	case enOperationType::Add:
		cout << "+";
		break;

	case enOperationType::Minus:
		cout << "-";
		break;

	case enOperationType::Multi:
		cout << "x";
		break;

	case enOperationType::divi:
		cout << "/";
		break;
	default:
		cout << "Mix";
		break;
	}
}

int PlayerAnswer()
{
	int Answer;
	cin >> Answer;
	return Answer;
}



strQuestion GenerateQuestion(enQuestionLevel QuestionLevel,enOperationType Operation)
{
	strQuestion Question;

	if (QuestionLevel == enQuestionLevel::Mix)
	{
		QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);
	}

	if (Operation == enOperationType::MixOP)
	{
		Operation = (enOperationType)RandomNumber(1, 4);
	}

	Question.OperationType = Operation;
	Question.QuestionLevel= QuestionLevel;

	switch (QuestionLevel)
	{
	case enQuestionLevel::easy:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);
		Question.TheRightAnswer = SimpleCalculate(Question.Number1, Question.Number2, Operation);
		return Question;


	case enQuestionLevel::middle:
		Question.Number1 = RandomNumber(10, 20);
		Question.Number2 = RandomNumber(10, 20);
		Question.TheRightAnswer = SimpleCalculate(Question.Number1, Question.Number2, Operation);
		return Question;


	case enQuestionLevel::Hard:
		Question.Number1 = RandomNumber(20, 50);
		Question.Number2 = RandomNumber(20, 50);
		Question.TheRightAnswer = SimpleCalculate(Question.Number1, Question.Number2, Operation);
		return Question;
	}
}


void ScreenColor(bool Answer)
{
	if (Answer)
	{
		system("color 2F");
	}

	else
	{
		system("color 4F");
		cout << "\a";
	}
}


void printTheQuestion(strQuizz Quizz,short QuestionNum)
{
	cout << "Question[" << QuestionNum + 1 << "/" << Quizz.NumberOFQuestions << "]" << endl;
	cout << Quizz.QuestionsList[QuestionNum].Number1 << endl;
	cout << Quizz.QuestionsList[QuestionNum].Number2 << "  ";

	GetOperationType(Quizz.QuestionsList[QuestionNum].OperationType);
	cout << "\n----------" << endl;
}

void CheckTheCorrectAnswer(strQuizz& Quizz,short QuestionNum)
{
	if (Quizz.QuestionsList[QuestionNum].PlayerAnswer != Quizz.QuestionsList[QuestionNum].TheRightAnswer)
	{
		Quizz.NumberOFWRongAnswer += 1;
		Quizz.QuestionsList[QuestionNum].TheAnswer = false;

		cout << "WRong Answer......" << endl;
		cout << "The Right Answer is :" << Quizz.QuestionsList[QuestionNum].TheRightAnswer <<endl<< endl<<endl;
	}
	else
	{
		Quizz.QuestionsList[QuestionNum].TheAnswer = true;
		Quizz.NumberOFCorrectAnswer += 1;
		
		cout << "Right Answer..........!\n\n" << endl;
	}

	ScreenColor(Quizz.QuestionsList[QuestionNum].TheAnswer);
}

void AskAndPrintAndCorrect_it(strQuizz& Quizz)
{
	for (short QuestionNum = 0;QuestionNum < Quizz.NumberOFQuestions;QuestionNum++)
	{
		printTheQuestion(Quizz, QuestionNum);
		Quizz.QuestionsList[QuestionNum].PlayerAnswer = PlayerAnswer();

		CheckTheCorrectAnswer(Quizz, QuestionNum);
	}

	Quizz.ispass = (Quizz.NumberOFCorrectAnswer > Quizz.NumberOFWRongAnswer);
}

void GenerateQuizzQuestions(strQuizz& Quizz)
{
	for (short QuestionNum = 0;QuestionNum < Quizz.NumberOFQuestions;QuestionNum++)
	{
		Quizz.QuestionsList[QuestionNum] = GenerateQuestion(Quizz.QuestionLevel, Quizz.OperationType);
	}
}

string GetFinalResult(bool Quizz)
{
	if (Quizz)
		return "PASS";
	else
		return "Failed";
}

string GetQustionLevel(enQuestionLevel QuestionLevel)
{
	string ArrLevels[3] = { "Easy","Midle","Hard" };
	return ArrLevels[QuestionLevel - 1];
}


string GetQustionOperation(enOperationType operation)
{
	switch (operation)
	{
	case enOperationType::Add:
		return "+";
		break;

	case enOperationType::divi:
		return "/";
		break;

	case enOperationType::Minus:
		return "-";
		break;

	case enOperationType::Multi:
		return "x";
		break;

	default:
		return "MixOp";
	}
}

void PrintQuizzResult(strQuizz Quizz)
{
	cout << "\n----------------------------\n";
	cout << "The Final Result	:" << GetFinalResult(Quizz.ispass);
	cout << "\n------------------------------\n";

	cout << "Number OF Questions	:" << Quizz.NumberOFQuestions << endl;
	cout << "Question Level		:" << GetQustionLevel(Quizz.QuestionLevel) << endl;
	cout << "Operation Type		:" << GetQustionOperation(Quizz.OperationType) << endl;
	cout << "Number OF Right Answer	:" << Quizz.NumberOFCorrectAnswer << endl;
	cout << "Number OF Wrong Answer	:" << Quizz.NumberOFWRongAnswer << endl;
	cout << "\n-----------------------------------------\n";
}


void Rested_Screen()
{
	system("cls");
	system("color 0F");
}

void PlayGame()
{
	strQuizz Quizz;
	Quizz.NumberOFQuestions = HowManyQuestionsYouWant();
	Quizz.QuestionLevel = ReadLevelQuestion();
	Quizz.OperationType = ReadOperationType();

	GenerateQuizzQuestions(Quizz);
	AskAndPrintAndCorrect_it(Quizz);
	PrintQuizzResult(Quizz);
}



void StartTheGame()
{
	char Againn = 'y';
	do
	{
		Rested_Screen();
		PlayGame();

		cout << "Do You Want Start Again??\n";
		cin >> Againn;
	} while (Againn == 'Y' || Againn == 'y');
}

int main()
{
	srand((unsigned)time(NULL));
	StartTheGame();

	return 0;
}