// pract12.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <windows.h>
#include <ctime>
#include <cstdlib>

using namespace std;

int main() {
    setlocale(LC_ALL, "rus");

    // Создание или открытие именованного мьютекса
    HANDLE hMutex = CreateMutex(NULL, TRUE, L"Local\\PrinterMutex");

    if (hMutex == NULL) {
        cout << "Ошибка создания мьютекса!" << endl;
        return 1;
    }

    cout << "Принтер запущен" << endl;

    // Счетчик времени простоя
    int idleTime = 0;
    const int MAX_IDLE_TIME = 600;

    srand(time(0)); // Инициализация генератора случайных чисел

    while (true) {
        cout << "Ожидание задания" << endl;

        // Ждем захвата мьютекса клиентом. 
        DWORD waitResult = WaitForSingleObject(hMutex, 1000);

        if (waitResult == WAIT_OBJECT_0) {
            // Клиент захватил мьютекс и отпустил его
            // Сбрасываем таймер простоя, так как клиент активен
            idleTime = 0;

            // Переход в состояние "Печать"
            cout << "[Принтер] Печать началась" << endl;

            // Генерация времени печати от 5 до 15 секунд
            int printTime = (rand() % 11) + 5;

            // Имитация работы
            Sleep(printTime * 1000);

            // Проверка на ошибку (если печать > 10 секунд)
            if (printTime > 10) {
                cout << "[Принтер] Ошибка печати (слишком долго)!" << endl;
            }
            else {
                cout << "[Принтер] Печать успешна" << endl;
            }

            cout << "[Принтер] Готово. Ожидание следующего клиента." << endl;
            WaitForSingleObject(hMutex, INFINITE);
        }
        else if (waitResult == WAIT_TIMEOUT) {
            // Никто не взял мьютекс в течение 1 секунды
            idleTime++;
            // Проверка тайм-аута 10 минут
            if (idleTime >= MAX_IDLE_TIME) {
                cout << "[Принтер] Клиентов нет 10 минут. Выключение." << endl;
                break; // Выход из цикла, программа завершится
            }
            WaitForSingleObject(hMutex, INFINITE);
        }
    }

    // Закрытие дескриптора мьютекса
    ReleaseMutex(hMutex);
    CloseHandle(hMutex);
    return 0;
}
