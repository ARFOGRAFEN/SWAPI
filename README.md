=====RUS=====
Версия 0.2:
- Добавлен параметр show для всего кроме swWINDOW;
- Чекбоксы;
- Создание текста

Для установки просто скачайте файл «swapi.h»;
поместите его в корневой каталог вашего проекта;
импортируйте его в свой основной файл.

#include "swapi.h"

int WINAPI wWinMain(PARAMS_SWAPI)
{
    const wchar_t CLASS_NAME[]  = L"WINCLASS";
    swWINDOW Win(hInstance);
    Win.REGISTRATION(CLASS_NAME);
    Win.CREATE(CLASS_NAME, L"APP3", 600, 200, 600, 600);
    Win.SHOW(nCmdShow); 
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
