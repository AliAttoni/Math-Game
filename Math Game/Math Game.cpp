#include<iostream>
#include<time.h>
#include<cstdlib>

using namespace std;

enum enLevel_Qustions { Easy_Leve = 1 , Mid_Level = 2 , Hard_Level = 3 , Mix_Level };
enum enOperation_Type { Add = 1 , Sub = 2 , Mul = 3 , Div = 4 , MixOP = 5  };

struct stQusiton
{
	int Number_1 = 0;
	int Number_2 = 0;
	enOperation_Type Operation_Type;
	enLevel_Qustions Level_Qustion;
	int Right_Answer = 0;
	int User_Answer = 0;
};

struct stQuiz
{
	stQusiton Qustion[100];
	int Number_of_Qustion = 0;
	enOperation_Type Operation_Type;
	enLevel_Qustions Level_Qustion;
	int Number_OF_RightAnswer = 0;
	int Number_OF_WrongAnswer = 0;
	bool Pass = false;
};


int ReadNumber()
{
	int Number;
	cin >> Number;
	return Number;
}

int ReadHowManyQustion()
{
	short NumberOfQustion = 0;
	do {
		cout << "How many Qustion you want to answer ? ";
		cin >> NumberOfQustion;
	} while (NumberOfQustion < 1 || NumberOfQustion > 10);
	return NumberOfQustion;
}

enOperation_Type ReadOp()
{
	short OP = 0;
	do {
		cout << "Enter the Operation you wnat [+]:1 [-]:2 [*]:3 [/]:4 [MIX]:5 ?";
		cin >> OP;
	} while (OP < 1 || OP > 5);
	return enOperation_Type(OP);
}

enLevel_Qustions ReadLevelQustions()
{
	short Level = 0;
	do {
		cout << "Enter the level Qustion you want : [Easy]:1 [Mid]:2 [Hard]:3 [MixLeve]:4  ?";
		cin >> Level;
	} while (Level < 1 || Level > 4);
	return (enLevel_Qustions)Level;
}

int RandomNumber(int from , int to )
{
	return rand() % (to - from + 1) + from;
}

string RetrunOperationType(enOperation_Type Operation)
{
	string arr_OperationType[5] = { "+","-","*","/","Mix" };
	return arr_OperationType[Operation-1];
}

string RetrunLevelQustion(enLevel_Qustions Level)
{
	string arr_LevelQustion[4] = { "Easy" , "Mid" , "Hard" , "Mix"};
	return arr_LevelQustion[Level -1];
}

int FillNumber(stQuiz Quiz)
{
	if (Quiz.Level_Qustion == enLevel_Qustions::Mix_Level)
		Quiz.Level_Qustion = (enLevel_Qustions)RandomNumber(1, 3);

	if (Quiz.Level_Qustion == enLevel_Qustions::Easy_Leve)
		return RandomNumber(1, 10);

	else if (Quiz.Level_Qustion == enLevel_Qustions::Mid_Level)
		return RandomNumber(10, 50);

	else
		return RandomNumber(50, 100);
}

double SimpleCalculate(double Number_1, double Number_2 , enOperation_Type Op)
{
	if (Op == enOperation_Type::MixOP)
		return enOperation_Type(RandomNumber(1, 4));

	if (enOperation_Type::Add == Op)
		return Number_1 + Number_2;
	else if (Op == enOperation_Type::Sub)
		return Number_1 - Number_2;
	else if (Op == enOperation_Type::Mul)
		return Number_1 * Number_2;
	else
		return Number_1 / Number_2;
}

enOperation_Type OP(enOperation_Type op)
{
	if (op == enOperation_Type::MixOP)
		return (enOperation_Type)RandomNumber(1, 4);
}

stQusiton FillQustion(stQuiz Quiz)
{
	stQusiton Qustion;
	Qustion.Number_1 = FillNumber(Quiz);
	Qustion.Number_2 = FillNumber(Quiz);
	Qustion.Level_Qustion = Quiz.Level_Qustion;
	Qustion.Operation_Type = OP(Quiz.Operation_Type);
	Qustion.Right_Answer = SimpleCalculate(Qustion.Number_1, Qustion.Number_2, Qustion.Operation_Type);
	return Qustion;
}

void GenerateQustions( stQuiz& Quiz )
{
	for (int i = 0; i < Quiz.Number_of_Qustion; i++)
	{
		Quiz.Qustion[i] = FillQustion(Quiz);
	}
}

void TheCompareBetweenUserAnswerandRightAnswer(stQuiz& Quiz , int Number_Qustion )
{
	if (Quiz.Qustion[Number_Qustion].User_Answer == Quiz.Qustion[Number_Qustion].Right_Answer)
	{
		system("color 2f");
		cout << "Right Answer :)" << endl;
		Quiz.Number_OF_RightAnswer++;
	}
	else
	{
		system("color 4f");
		cout << "Wrong Answer :(" << endl;
		cout << "The Right Answer is : " << Quiz.Qustion[Number_Qustion].Right_Answer << endl ;
		Quiz.Number_OF_WrongAnswer++;
	}
}

void ReadUserAnswer(stQuiz& Quiz)
{
	for (int i = 0; i < Quiz.Number_of_Qustion; i++)
	{
		cout << Quiz.Qustion[i].Number_1 << endl;
		cout << Quiz.Qustion[i].Number_2 << "\t" << RetrunOperationType(Quiz.Qustion[i].Operation_Type) << endl;
		cout << "--------" << endl;
		Quiz.Qustion[i].User_Answer = ReadNumber();

		TheCompareBetweenUserAnswerandRightAnswer(Quiz, i);
	}
}

void PrintTheResultOFQuiz(stQuiz Quiz)
{
	cout << "\n-------------------------------\n";
	if (Quiz.Number_OF_RightAnswer > Quiz.Number_OF_WrongAnswer) {
		cout << "\t You are pass \n";
		system("color 2f");
	}
	else
	{
		cout << "\tYou are Fail\n";
		system("color 4f ");
	}	
	cout << "\n-------------------------------\n\n";


	cout << "-----------------------------------\n";
	cout << "The Number of Qustions : " << Quiz.Number_of_Qustion << endl;
	cout << "The Operation Type in Quiz : " << RetrunOperationType(Quiz.Operation_Type) << endl;
	cout << "The Level Qustion in Quiz : " << RetrunLevelQustion(Quiz.Level_Qustion) << endl;
	cout << "The Number OF Right Answer is : " << Quiz.Number_OF_RightAnswer << endl;
	cout << "The Number OF Wrong Answe is : " << Quiz.Number_OF_WrongAnswer << endl;
	cout << "-----------------------------------\n";
}

void Play_Game()
{
	stQuiz Quiz;
	Quiz.Number_of_Qustion = ReadHowManyQustion();
	Quiz.Level_Qustion = ReadLevelQustions();
	Quiz.Operation_Type = ReadOp();

	GenerateQustions(Quiz);
	ReadUserAnswer(Quiz);
	PrintTheResultOFQuiz(Quiz);
}

void ClearScren()
{
	system("color 0f");
	system("cls");
}

void start_Game()
{
	char PlayAgin = 'Y';
	do {
		ClearScren();
		Play_Game();
		cout << "Do you want to Play Agin ? [Y/N] ";
		cin >> PlayAgin;
	} while (toupper(PlayAgin)== 'Y');
}

int main()
{
	srand((unsigned)time(NULL));
	start_Game();
}