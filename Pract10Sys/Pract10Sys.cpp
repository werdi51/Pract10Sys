// Pract10Sys.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <vector>


std::vector<PROCESS_INFORMATION> Works;

wchar_t path[] = L"HardWork.exe";

int main()
{

	for (int i = 0; i < 4; i++)
	{
		HANDLE potok;
		DWORD Id

			CreateThread()
		/*STARTUPINFO process;
		PROCESS_INFORMATION info;
		ZeroMemory(&process, sizeof(STARTUPINFO));
		process.cb = sizeof(STARTUPINFO);

		CreateProcess(path, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &process, &info);

		Works.push_back(info);*/
	}

	SetPriorityClass(&Works[0], IDLE_PRIORITY_CLASS);
	SetPriorityClass(&Works[1], NORMAL_PRIORITY_CLASS);
	SetPriorityClass(&Works[2], HIGH_PRIORITY_CLASS);
	SetPriorityClass(&Works[3], REALTIME_PRIORITY_CLASS);

	ExitProcess()





	






}
