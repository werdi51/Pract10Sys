// Pract10Sys.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <vector>

using namespace std;

HANDLE Work1 = NULL;
HANDLE Work2 = NULL;
HANDLE Work3 = NULL;
HANDLE Work4 = NULL;
HANDLE Counter = NULL;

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
		{
			cout << "Поток 4  " << result4;
			if (Work4 != NULL)
				cout << " приоритет: " << GetThreadPriority(Work4);
			cout << endl;
		}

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
	switch (id)
	{
	case 0:
		if (Work1 != NULL)
			SetThreadPriority(Work1, priority);
		break;
	case 1:
		if (Work2 != NULL)
			SetThreadPriority(Work2, priority);
		break;
	case 2:
		if (Work3 != NULL)
			SetThreadPriority(Work3, priority);
		break;
	case 3:
		if (Work4 != NULL)
			SetThreadPriority(Work4, priority);
		break;
	}

	result1 = 0;
	result2 = 0;
	result3 = 0;
	result4 = 0;
}

void ChangePriority(int id)
{
	system("cls");
	int choise_priority;
	cout << "Какой приоритет выбираете\n1.Фоновый\n2.низкий\n3.ниже нормы\n4.нормальный\n5.выше нормы\n6.высший\n";
	cin >> choise_priority;

	int priority = THREAD_PRIORITY_NORMAL;

	switch (choise_priority)
	{
	case 1: { ConfirmChangePriority(THREAD_PRIORITY_IDLE, id); break; }
	case 2: { ConfirmChangePriority(THREAD_PRIORITY_LOWEST, id); break; }
	case 3: { ConfirmChangePriority(THREAD_PRIORITY_BELOW_NORMAL, id); break; }
	case 4: { ConfirmChangePriority(THREAD_PRIORITY_NORMAL, id); break; }
	case 5: { ConfirmChangePriority(THREAD_PRIORITY_ABOVE_NORMAL, id); break; }
	case 6: { ConfirmChangePriority(THREAD_PRIORITY_HIGHEST, id); break; }
	default:
		break;
	}
}

int main()
{
	setlocale(0, "rus");
	SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);

	int choise = 0;

	DWORD Id;

	Work1 = CreateThread(NULL, 0, Fibonachi, (LPVOID)(INT_PTR)0, 0, &Id);
	Exit.push_back(Id);

	Work2 = CreateThread(NULL, 0, Fibonachi, (LPVOID)(INT_PTR)1, 0, &Id);
	Exit.push_back(Id);

	Work3 = CreateThread(NULL, 0, Fibonachi, (LPVOID)(INT_PTR)2, 0, &Id);
	Exit.push_back(Id);

	SetThreadPriority(Work1, THREAD_PRIORITY_IDLE);
	SetThreadPriorityBoost(Work1, FALSE);
	SetThreadPriority(Work2, THREAD_PRIORITY_BELOW_NORMAL);
	SetThreadPriorityBoost(Work2, FALSE);
	SetThreadPriority(Work3, THREAD_PRIORITY_HIGHEST);
	SetThreadPriorityBoost(Work3, FALSE);


	Counter = CreateThread(NULL, 0, CounterShow, NULL, 0, &Id);
	Exit.push_back(Id);

	schet = true;

	while (true)
	{
		system("cls");

		cout << "1.Поменять приоритет потока 1 текущий: " << GetThreadPriority(Work1) << endl;
		cout << "2.Поменять приоритет потока 2 текущий: " << GetThreadPriority(Work2) << endl;
		cout << "3.Поменять приоритет потока 3 текущий: " << GetThreadPriority(Work3) << endl;
		cout << "4.Запустить Нагрузчик" << endl;
		cin >> choise;

		switch (choise)
		{
		case 1: { ChangePriority(0); break; }
		case 2: { ChangePriority(1); break; }
		case 3: { ChangePriority(2); break; }
		case 4:
		{
			if (Work4 != NULL)
			{
				break;
			}

			Work4 = CreateThread(NULL, 0, Fibonachi, (LPVOID)(INT_PTR)3, 0, &Id);
			Exit.push_back(Id);

			SetThreadPriority(Work4, THREAD_PRIORITY_TIME_CRITICAL);
			SetThreadPriorityBoost(Work4, TRUE);

			result1 = 0;
			result2 = 0;
			result3 = 0;
			result4 = 0;

			break;
		}
			default:
			{
				break;
			}
		}
	}
}
