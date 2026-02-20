// Client.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "rus");

    // Настройка приоритета
    if (argc > 1) {
        int priority = atoi(argv[1]);
        if (priority == 1) SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
        else if (priority == 3) SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
        else SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS);

        cout << "[Клиент] Приоритет установлен." << endl;
    }

    // Открытие существующего мьютекса
    HANDLE hMutex = OpenMutex(MUTEX_ALL_ACCESS, FALSE, L"Local\\PrinterMutex");

    if (hMutex == NULL) {
        cout << "[Клиент] Принтер не найден (запустите Printer.exe)!" << endl;
        return 1;
    }

    cout << "[Клиент] Принтер найден. Нажмите Enter для отправки задания" << endl;
    cin.get(); // Ждем нажатия клавиши Enter

    // Захват мьютекса
    cout << "[Клиент] Захват мьютекса" << endl;
    WaitForSingleObject(hMutex, INFINITE);

    cout << "[Клиент] Задание отправлено на печать!" << endl;

    // Освобождение мьютекса сразу после отправки
    ReleaseMutex(hMutex);

    cout << "[Клиент] Ожидание завершения печати принтером" << endl;

    Sleep(2000);
    cout << "[Клиент] Печать завершена" << endl;

    CloseHandle(hMutex);
    return 0;
}
