=RUS=
Версия 0.4:

Изменение размера (SET_SIZE) для swWINDOW, swBUTTON, swEDIT, swTEXT;

Изменение позиции (SET_POSITION) для swBUTTON, swEDIT, swTEXT;

Настройка шрифта (SET_FONT) для swBUTTON, swEDIT, swTEXT;

Изменение цвета фона (SET_BACKGROUND) для swWINDOW, swBUTTON, swEDIT, swTEXT;

Изменение цвета текста (SET_COLOR) для swBUTTON, swEDIT, swTEXT.

Установка
Скачайте файл swapi.h.
Поместите его в корневой каталог вашего проекта.
Подключите заголовок в основном файле: #include "swapi.h".

Пример использования (v0.4)

#include "swapi.h"

int WINAPI wWinMain(PARAMS_SWAPI)
{
    const wchar_t CLASS_NAME[] = L"WINCLASS";

    swWINDOW Win(hInstance);
    Win.REGISTRATION(CLASS_NAME);
    Win.CREATE(CLASS_NAME, L"APP4", 600, 200, 600, 400);
    Win.SET_BACKGROUND(30, 30, 36);

    HWND hWin = Win.GET_HANDLE();

    swTEXT Label(hWin);
    Label.CREATE(L"Ожидание...", 30, 20, 300, 30);
    Label.SET_FONT(L"Segoe UI", 0, 20);
    Label.SET_COLOR(240, 240, 245);
    Label.SET_BACKGROUND(30, 30, 36);

    swEDIT Edit(hWin, hInstance);
    Edit.CREATE(101, L"", 30, 65, 250, 30);
    Edit.SET_FONT(L"Segoe UI", 0, 18);
    Edit.SET_COLOR(255, 255, 255);
    Edit.SET_BACKGROUND(45, 45, 52);

    swBUTTON BtnSet(hWin);
    BtnSet.CREATE(102, L"Записать", 30, 115, 120, 35);
    BtnSet.SET_FONT(L"Segoe UI", 0, 16);
    BtnSet.SET_COLOR(255, 255, 255);
    BtnSet.SET_BACKGROUND(70, 130, 180);
    BtnSet.ON_CLICK([&]() {
        Label.SET_TEXT(Edit.GET_TEXT().c_str());
    });

    swBUTTON BtnClear(hWin);
    BtnClear.CREATE(103, L"Очистить", 160, 115, 120, 35);
    BtnClear.SET_FONT(L"Segoe UI", 0, 16);
    BtnClear.SET_COLOR(255, 255, 255);
    BtnClear.SET_BACKGROUND(180, 70, 70);
    BtnClear.ON_CLICK([&]() {
        Label.CLEAR();
    });

    Win.SHOW(nCmdShow);
    return 0;
}
