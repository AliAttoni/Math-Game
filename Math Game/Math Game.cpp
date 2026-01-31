#include<iostream>
#include<cstdlib>
#include<time.h>

using namespace std;

enum Level_Qustion { Easy = 1 , Mid = 2 , Hard = 3 , Mix = 4 };
enum Operation_type { Add = 1 , Sub = 2 , Mul = 3 , Div = 4 , mix = 5 };

struct stQustion
{
	Operation_type Operation;
	Level_Qustion LvlQustion;
	int Number_1 = 0;
	int Number_2 = 0;
	int User_Answer;
	int Right_Answer;
};

struct stQuiz {
	int Number_Of_Qustion = 0;
	Operation_type Operation ;
	Level_Qustion LvlQustion;
	int Numbre_OF_wrong_Answer = 0;
	int Numbre_OF_Right_Answer = 0;
	bool Final_Result;
};

int ReadNumber(string message)
{
	int Number = 0;
	cout << message;
	cin >> Number;
	return Number;
}

int RandomAcces(int from, int to)
{
	int Random = rand() % (to - from + 1) + from;
	return Random;
}

void Right_Answer()
{
	system("color 2f");
	cout << "Right answer :)\n";
}

string enum_to_char(Operation_type op)
{
	string arr_Operation_Type[4] = { "+" , "-" ,"*"  ,"/"};
	if (op != Operation_type::mix)
		return arr_Operation_Type[op - 1];
	else
		return "mix";
}

string enum_to_string(Level_Qustion level)
{
	string arr_of_level[4] = { "easy" ,"Mid" ,"hard" , "mix" };
	return arr_of_level[level - 1];
}

int Calculate_Right_answer(int Number_1, int Number_2, Operation_type op)
{
	if (op == Operation_type::mix)
		op = (Operation_type)RandomAcces(1, 3);

	if (op == Operation_type::Add)  return Number_1 + Number_2;

	else if (op == Operation_type::Sub) return Number_1 - Number_2;

	else if (op == Operation_type::Mul) return Number_1 * Number_2;

	else return Number_1 / Number_2;
}

void Wrong_Answer( int Number_1 , int Number_2 , Operation_type op)
{
	system("color 4f");
	cout << "Wrong answer :(\n";
	cout << "the Right answer is : ";
	cout << Calculate_Right_answer(Number_1, Number_2, op) << endl;
}

int RandomNumber(Level_Qustion level)
{
	switch (level)
	{
	case Level_Qustion::Easy:
		return RandomAcces(1, 10);
	case Level_Qustion::Mid:
		return RandomAcces(1, 20);
	case Level_Qustion::Hard:
		return RandomAcces(50, 100);
	default :
		return RandomAcces(1, 100);
	}
}

void PrintInfoQuiz(stQuiz Quiz)
{
	cout << "\n---------------------------------------------\n";
	cout << "The number of qustion : " << Quiz.Number_Of_Qustion << endl;
	cout << "The operation type is : " << enum_to_char(Quiz.Operation) << endl;
	cout << "The level of Qustions is : " << enum_to_string(Quiz.LvlQustion) << endl;
	cout << "The Number of right answer : " << Quiz.Numbre_OF_Right_Answer << endl;
	cout << "The Number of wrong answer : " << Quiz.Numbre_OF_wrong_Answer << endl;
	cout << "\n---------------------------------------------\n";
}

void clearScren()
{
	system("color 0f");
	system("cls");
}

void PrintFinalResult(stQuiz Quiz)
{
	if (Quiz.Numbre_OF_Right_Answer > Quiz.Numbre_OF_wrong_Answer)
	{
		system("color 2f");
		cout << "\n---------------------------------------------\n";
		cout << "\t\tyou are pass :)\n";
		cout << "\n---------------------------------------------\n";
	}
	else
	{
		system("color 4f");
		cout << "\n---------------------------------------------\n";
		cout << "\t\tyou are fail \n";
		cout << "\n---------------------------------------------\n";
	}
}

int  OP(int OP) {
	if ( (Operation_type)OP == Operation_type::mix )
		return (Operation_type) RandomAcces(1, 3);

	switch (OP)
	{
	case Operation_type::Add:
		return 1;
	case Operation_type::Sub:
		return 2;
	case Operation_type::Mul:
		return 3;
	default:
		return 4;
	}
}

void Qustion( stQuiz& quiz)
{
	stQustion Qustion;
	Qustion.Number_1 = RandomNumber(quiz.LvlQustion);
	Qustion.Number_2 = RandomNumber(quiz.LvlQustion);
	Qustion.Operation = (Operation_type)OP(quiz.Operation);
	Qustion.Right_Answer = Calculate_Right_answer(Qustion.Number_1, Qustion.Number_2, Qustion.Operation);
	cout << Qustion.Number_1 << endl;
	cout << Qustion.Number_2 << " " << enum_to_char(Qustion.Operation) << endl;
	cout << "--------" << endl;
	Qustion.User_Answer = ReadNumber("");
	if (Qustion.User_Answer == Qustion.Right_Answer) 
	{
		quiz.Numbre_OF_Right_Answer++;
		Right_Answer();
	}
	else {
		quiz.Numbre_OF_wrong_Answer++;
		Wrong_Answer(Qustion.Number_1, Qustion.Number_2, Qustion.Operation);
	}
		
}

void Quiz()
{
	stQuiz Quiz;
	Quiz.Number_Of_Qustion = ReadNumber("How Many Qustion you want to answer ? ");

	Quiz.Operation = (Operation_type)ReadNumber("Enter the Operation type you wnat : [+]1 [-]2 [*]3 [/]4 Mix[5]  ? ");

	Quiz.LvlQustion = (Level_Qustion)ReadNumber("Level Quistion you want : [1]Easy [2]Mid [3]Hard [4]Mix :");

	for (int i = 1; i <= Quiz.Number_Of_Qustion; i++)
	{
		cout << "[" << i << "/" << Quiz.Number_Of_Qustion << "]" << endl;
		Qustion(Quiz);
	}
	PrintFinalResult(Quiz);
	PrintInfoQuiz(Quiz);
}

int main()
{
	srand((unsigned)time(NULL));
	char Game_ON = 'Y';
	do {
		clearScren();
		Quiz();
		cout << "Enter if you want to play againg [Y/N] : ";
		cin >> Game_ON;
		Game_ON = toupper(Game_ON);
	} while (Game_ON == 'Y');
}