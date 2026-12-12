=====RUS=====
Версия 0.1 упрощает:
- Создание и регистрацию окна;
- Создание кнопки;
- Создание поля ввода эдит 
- Указание параметров вВинМаин одним подготовленным директивом препроцссора

Для установки просто скачайте файл «swapi.h»;
поместите его в корневой каталог вашего проекта;
импортируйте его в свой основной файл.

=====ENG=====
Version 0.1 simplifies:
- Window creation and registration;
- Button creation;
- Creation of an edit input field;
- Specification of parameters in WinMain using a single pre-prepared preprocessor directive.


To install, simply download the file "swapi.h";
Place it in the root directory of your project;
Import it into your main file. 

Code for creating a basic window:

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
