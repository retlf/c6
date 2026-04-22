#include <iostream>
#include <Windows.h>
#include <conio.h>

int main() {
    setlocale(0, "rus");

    HANDLE hEvent = OpenEvent(EVENT_MODIFY_STATE, FALSE, L"MyEvent1");
    if (hEvent == NULL) {
        std::cout << "Не удалось открыть событие 1" << std::endl;
        return GetLastError();
    }

    SetEvent(hEvent);
    std::cout << "Событие 1 отправлено" << std::endl;

    CloseHandle(hEvent);
    _getch();
    return 0;
}