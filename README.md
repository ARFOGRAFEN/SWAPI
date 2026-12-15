=====RUS=====
Версия 0.3:
- Обработка событий клика через ON_CLICK;
- SET_TEXT для swTEXT;
- GET_TEXT для swTEXT и swEDIT;
- CLEAR() для swTEXT.

Для установки просто скачайте файл «swapi.h»;
поместите его в корневой каталог вашего проекта;
импортируйте его в свой основной файл.

#include "swapi.h"

int WINAPI wWinMain(PARAMS_SWAPI)
{
    const wchar_t CLASS_NAME[] = L"WINCLASS";

    swWINDOW Win(hInstance);
    Win.REGISTRATION(CLASS_NAME);
    Win.CREATE(CLASS_NAME, L"APP3", 600, 200, 600, 600);

    HWND hWin = Win.GET_HANDLE();

    swTEXT Label(hWin);
    Label.CREATE(L"Ожидание...", 30, 20, 300, 25);

    swEDIT Edit(hWin, hInstance);
    Edit.CREATE(101, L"", 30, 55, 250, 25);

    swBUTTON BtnSet(hWin);
    BtnSet.CREATE(102, L"Записать", 30, 95, 110, 30);
    BtnSet.ON_CLICK([&]() {
        Label.SET_TEXT(Edit.GET_TEXT().c_str());
    });

    swBUTTON BtnClear(hWin);
    BtnClear.CREATE(103, L"Очистить", 150, 95, 110, 30);
    BtnClear.ON_CLICK([&]() {
        Label.CLEAR();
    });

    Win.SHOW(nCmdShow);
    return 0;
}
