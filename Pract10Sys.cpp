// Pract10Sys.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <vector>

using namespace std;

std::vector<HANDLE> Works;

volatile int result1 = 0;
volatile int result2 = 0;
volatile int result3 = 0;
volatile int result4 = 0;

std::vector<DWORD> Exit;

bool schet = false;


DWORD WINAPI CounterShow(LPVOID smg)
{
	while (true)
	{

		if (result1 != 0)
			cout << "Поток 1  " << result1 << endl;

		if (result2 != 0)
			cout << "Поток 2  " << result2 << endl;

		if (result3 != 0)
			cout << "Поток 3  " << result3 << endl;

		if (result4 != 0)
			cout << "Поток 4  " << result4 <<" его приоритет>> " << GetThreadPriority(Works[3]) <<endl;

		cout << "" << endl;
		Sleep(3000);

	}
}


DWORD WINAPI Fibonachi(LPVOID smg)
{
	int id = (int)(INT_PTR)smg;
	int counter = 0;
	int max = 1000;

	while (true)
	{
		counter++;

		if (counter==max)
		{
			counter = 0;

			switch (id)
			{
			case 0: result1++; break;
			case 1: result2++; break;
			case 2: result3++; break;
			case 3: result4++; break;
			}
		}
	}
}
void ConfirmChangePriority(int priority,int id)
{
	SetThreadPriority(Works[id], priority);
	result1 = 0, result2 = 0, result3 = 0, result4 = 0;
}

void ChangePriority(int id)
{
	system("cls");
	int choise_priority;
	cout << "Какой преоритет выбираете\n1.Фоновый\n2.низкий\n3.ниже нормы\n4.нормальный\n5.выше нормы\n6.высший";
	cin >> choise_priority;

	switch (choise_priority)
	{
	case 1: { ConfirmChangePriority(THREAD_PRIORITY_IDLE,id); break; }
	case 2: { ConfirmChangePriority(THREAD_PRIORITY_LOWEST,id); break; }
	case 3: { ConfirmChangePriority(THREAD_PRIORITY_BELOW_NORMAL,id); break; }
	case 4: { ConfirmChangePriority(THREAD_PRIORITY_NORMAL,id); break; }
	case 5: { ConfirmChangePriority(THREAD_PRIORITY_ABOVE_NORMAL,id); break; }
	case 6: { ConfirmChangePriority(THREAD_PRIORITY_HIGHEST,id); break; }

	default:
		break;
	}
}

int main()
{
	setlocale(0, "rus");
	int choise = 0;


	for (int i = 0; i < 3; i++)
	{
		HANDLE potok;
		int inc = 10;
		DWORD Id;

		potok = CreateThread(NULL, 0, Fibonachi, (LPVOID)(INT_PTR)i, 0, &Id);

		Works.push_back(potok);
		Exit.push_back(Id);
	}

	SetThreadPriority(Works[0], THREAD_PRIORITY_IDLE);
	SetThreadPriority(Works[1], THREAD_PRIORITY_BELOW_NORMAL);
	SetThreadPriority(Works[2], THREAD_PRIORITY_HIGHEST);

	HANDLE potok;
	int inc = 10;
	DWORD Id;

	potok = CreateThread(NULL, 0, CounterShow, (void*)inc, 0, &Id);

	Exit.push_back(Id);

	schet = true;

	while (true)
	{
		system("cls");

		cout << "1.Поменять приоритет потока 1 текущий: " << GetThreadPriority(Works[0]) << endl;
		cout << "2.Поменять приоритет потока 2 текущий: " << GetThreadPriority(Works[1]) << endl;
		cout << "3.Поменять приоритет потока 3 текущий: " << GetThreadPriority(Works[2]) << endl;
		cout << "4.Запустить Нагрузчик" << endl;
		cout << "5.выйти" << endl;
		cin >> choise;
		switch (choise)
		{
		case 1: { ChangePriority(0); break;}
		case 2: { ChangePriority(1); break;}
		case 3: { ChangePriority(2); break;}
		case 4:
		{
			if (Works.size() == 4)
			{
				cout << "уже запущен" << endl;
				break;
			}

			HANDLE potok;
			int inc = 10;
			DWORD Id;

			potok = CreateThread(NULL, 0, Fibonachi, (LPVOID)(INT_PTR)3, 0, &Id);

			Works.push_back(potok);

			SetThreadPriority(Works[3], THREAD_PRIORITY_TIME_CRITICAL);

			SetThreadPriorityBoost(Works[3], true); 

			Exit.push_back(Id);

			result1=0, result2=0, result3=0, result4 = 0;

			break;
		}
		//case 5:
		//{
		//	if (!schet)
		//	{
		//		HANDLE potok;
		//		int inc = 10;
		//		DWORD Id;

		//		potok = CreateThread(NULL, 0, CounterShow, (void*)inc, 0, &Id);

		//		Exit.push_back(Id);

		//		schet = true;
		//		break;
		//	}


		//	break;
		//}
		case 5:
		{
			for (int i = 0; i < Exit.size(); i++)
			{
				ExitThread(Exit[i]);
			}
			return 0;
		}

		default:
		{
			cout << "нет такого выбора" << endl;
			break;
		}
			break;
		}

	

	}

}
