#include <iostream>
#include <Windows.h>
#include <conio.h>

int main() {
    setlocale(0, "rus");

    HANDLE hEvents[3];
    hEvents[0] = CreateEvent(NULL, FALSE, FALSE, L"MyEvent1");
    hEvents[1] = CreateEvent(NULL, FALSE, FALSE, L"MyEvent2");
    hEvents[2] = CreateEvent(NULL, FALSE, FALSE, L"MyEvent3");

    if (hEvents[0] == NULL || hEvents[1] == NULL || hEvents[2] == NULL) {
        std::cout << "Ошибка создания событий" << std::endl;
        return GetLastError();
    }

    std::cout << "Основной процесс запущен" << std::endl;
    std::cout << "Ожидание событий..." << std::endl;
    std::cout << "Если 10 секунд не будет ни одного события, программа завершится" << std::endl;

    bool running = true;
    int eventCount = 0;

    while (running) {
        DWORD waitResult = WaitForMultipleObjects(3, hEvents, FALSE, 10000);

        switch (waitResult) {
        case WAIT_OBJECT_0:
            eventCount++;
            std::cout << "Произошло событие 1" << std::endl;
            break;

        case WAIT_OBJECT_0 + 1:
            eventCount++;
            std::cout << "Произошло событие 2" << std::endl;
            break;

        case WAIT_OBJECT_0 + 2:
            eventCount++;
            std::cout << "Произошло событие 3" << std::endl;
            break;

        case WAIT_TIMEOUT:
            std::cout << "Время ожидания истекло. Новых событий не было" << std::endl;
            running = false;
            break;

        default:
            std::cout << "Ошибка ожидания события" << std::endl;
            running = false;
            break;
        }
    }

    std::cout << "Всего обработано событий: " << eventCount << std::endl;

    for (int i = 0; i < 3; i++) {
        CloseHandle(hEvents[i]);
    }

    std::cout << "Основной процесс завершен" << std::endl;
    _getch();
    return 0;
}