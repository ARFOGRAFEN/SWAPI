#include <windows.h>
#include <unordered_map>
#include <string>
#include <functional>
#include <d2d1.h>

class swGRAPHICS;
//События
using SWAPI_EVENT = std::function<void()>;

inline std::unordered_map<HWND, SWAPI_EVENT>& SWAPI_EVENTS()
{
    static std::unordered_map<HWND, SWAPI_EVENT> EVENTS;
    return EVENTS;
}
inline std::unordered_map<HWND, COLORREF>& SWAPI_COLORS()
{
    static std::unordered_map<HWND, COLORREF> COLORS;
    return COLORS;
}
inline std::unordered_map<HWND, HBRUSH>& SWAPI_BACKGROUNDS()
{
    static std::unordered_map<HWND, HBRUSH> BACKGROUNDS;
    return BACKGROUNDS;
}
inline std::unordered_map<HWND, swGRAPHICS*>& SWAPI_GRAPHICS()
{
    static std::unordered_map<HWND, swGRAPHICS*> GRAPHICS;
    return GRAPHICS;
}


LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
#define PARAMS_SWAPI HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow

//Окно
class swWINDOW{
private:
    HINSTANCE hInstance;
    HWND hWindow;
    HBRUSH hBackground;
public:
    swWINDOW(HINSTANCE hInstance) {
        this->hInstance = hInstance;
        this->hWindow = NULL;
        this->hBackground = NULL;
    }
    bool REGISTRATION(const wchar_t *CLASS_NAME) {
            WNDCLASSW wc = { };

            wc.lpfnWndProc   = WindowProc;
            wc.hInstance     = hInstance;
            wc.lpszClassName = CLASS_NAME;
            wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

            if (!RegisterClassW(&wc)) {
                return false;
            }

            return true;
    }
    bool CREATE(const wchar_t *CLASS_NAME, const wchar_t *TITLE, int POSX, int POSY, int WIDTH, int HEIGHT) {
        hWindow = CreateWindowExW(
            0,                             
            CLASS_NAME, TITLE,    
            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,            
            POSX, POSY, WIDTH, HEIGHT,
            NULL, NULL, hInstance, NULL        
        );
        if (hWindow == NULL) {
            return false;
        }
        return true;
    }
    void SHOW(int CMDSHOW) {
        ShowWindow(hWindow, CMDSHOW);
        MSG msg = { };
        while (GetMessage(&msg, NULL, 0, 0) > 0)
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    bool SET_SIZE(int WIDTH, int HEIGHT) {
        if (hWindow == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hWindow, NULL, 0, 0,
            WIDTH, HEIGHT,
            SWP_NOMOVE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_BACKGROUND(int R, int G, int B) {
        if (hWindow == NULL) {
            return false;
        }

        HBRUSH NEW_BRUSH = CreateSolidBrush(RGB(R, G, B));

        if (NEW_BRUSH == NULL) {
            return false;
        }

        SetClassLongPtrW(
            hWindow,
            GCLP_HBRBACKGROUND,
            (LONG_PTR)NEW_BRUSH
        );

        if (hBackground != NULL) {
            DeleteObject(hBackground);
        }

        hBackground = NEW_BRUSH;

        InvalidateRect(hWindow, NULL, TRUE);

        return true;
    }
    HWND GET_HANDLE() {
        if(hWindow != NULL) {
            return hWindow;
        }
        return NULL;
    }
};

//Кнопка
class swBUTTON {
private:
    HWND hWindow;
    HWND hButton;
    HFONT hFont;
    COLORREF hColor;
    HBRUSH hBackground;
    bool isCheckbox;
public:
    swBUTTON(HWND hWindow) {
        this->hWindow = hWindow;
        this->hButton = NULL;
        this->isCheckbox = false;
        this->hFont = NULL;
        this->hColor = RGB(0, 0, 0);
        this->hBackground = NULL;
    }    
    bool CREATE(int ID, const wchar_t *TITLE, int POSX, int POSY, int WIDTH, int HEIGHT,  bool SHOW = true) {
        hButton = CreateWindowW(
        L"BUTTON", TITLE,   
        WS_TABSTOP | (SHOW ? WS_VISIBLE : 0) | WS_CHILD | (isCheckbox ? BS_AUTOCHECKBOX : BS_OWNERDRAW), 
        POSX, POSY, WIDTH, HEIGHT,       
        hWindow, (HMENU)(INT_PTR)ID,      
        (HINSTANCE)GetWindowLongPtr(hWindow, GWLP_HINSTANCE), 
        NULL);

        GetStockObject(DEFAULT_GUI_FONT);

        if (hButton == NULL) {
            return false;
        }
        return true;
    }
    void ON_CLICK(SWAPI_EVENT FUNCTION) {
        if (hButton != NULL) {
            SWAPI_EVENTS()[hButton] = FUNCTION;
        }
    }

    bool isCHECKBOX() {
        isCheckbox = true;
        return isCheckbox;
    }

    bool SET_POSITION(int POSX, int POSY) {
        if (hButton == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hButton, NULL, POSX, POSY,
            0, 0,
            SWP_NOSIZE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_SIZE(int WIDTH, int HEIGHT) {
        if (hButton == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hButton, NULL, 0, 0,
            WIDTH, HEIGHT,
            SWP_NOMOVE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_FONT(const wchar_t* NAME, int WIDTH, int HEIGHT) {
        if (hButton == NULL) {
            return false;
        }
    
        HFONT NEW_FONT = CreateFontW(
            HEIGHT, WIDTH,
            0, 0,
            FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH,
            NAME
        );
    
        if (NEW_FONT == NULL) {
            return false;
        }
    
        SendMessageW(
            hButton,
            WM_SETFONT,
            (WPARAM)NEW_FONT,
            TRUE
        );
    
        if (hFont != NULL) {
            DeleteObject(hFont);
        }
    
        hFont = NEW_FONT;
    
        return true;
    }
    bool SET_COLOR(int R, int G, int B) {
        if (hButton == NULL) {
            return false;
        }
    
        hColor = RGB(R, G, B);
        SWAPI_COLORS()[hButton] = hColor;
    
        return true;
    }
    bool SET_BACKGROUND(int R, int G, int B) {
        if (hButton == NULL) {
            return false;
        }

        HBRUSH NEW_BRUSH = CreateSolidBrush(RGB(R, G, B));

        if (NEW_BRUSH == NULL) {
            return false;
        }

        SWAPI_BACKGROUNDS()[hButton] = NEW_BRUSH;

        if (hBackground != NULL) {
            DeleteObject(hBackground);
        }

        hBackground = NEW_BRUSH;

        InvalidateRect(hButton, NULL, TRUE);

        return true;
    }
    bool ENABLE() {
        if(hButton == NULL) {
            return false;
        }
        EnableWindow(hButton, true);
        return true;
    }
    bool DISABLE() {
        if(hButton == NULL) {
            return false;
        }
        EnableWindow(hButton, false);
        return true;
    }
    HWND GET_HANDLE() {
        if(hButton != NULL) {
            return hButton;
        }
        return NULL;
    }
};

//Поле ввода
class swEDIT {
private:
    HWND hEdit;
    HWND hWindow;
    HFONT hFont;
    HINSTANCE hInstance;
    COLORREF hColor;
    HBRUSH hBackground;
public:
    swEDIT(HWND hWindow, HINSTANCE hInstance) {
        this->hWindow = hWindow;
        this->hInstance = hInstance;
        this->hEdit = NULL;
        this->hFont = NULL;
        this->hColor = RGB(0, 0, 0);
        this->hBackground = NULL;
    }
    bool CREATE(int ID, const wchar_t *TEXT, int POSX, int POSY, int WIDTH, int HEIGHT, bool SHOW = true) {
        hEdit = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"EDIT", TEXT,
        WS_CHILD | (SHOW ? WS_VISIBLE : 0) | WS_TABSTOP | ES_AUTOHSCROLL,
        POSX, POSY, WIDTH, HEIGHT,
        hWindow, (HMENU)(INT_PTR)ID, hInstance,
        nullptr);

        if (hEdit == NULL) {
            return false;
        }
        return true;
    }

    std::wstring GET_TEXT() {
        if (hEdit == NULL || !IsWindow(hEdit)) {
            return L"";
        }

        int length = GetWindowTextLengthW(hEdit);
        wchar_t* buffer = new wchar_t[length + 1];

        GetWindowTextW(hEdit, buffer, length + 1);

        std::wstring GETED_TEXT(buffer);
        delete[] buffer;

        return GETED_TEXT;
    }

    bool SET_POSITION(int POSX, int POSY) {
        if (hEdit == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hEdit, NULL, POSX, POSY,
            0, 0,
            SWP_NOSIZE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_SIZE(int WIDTH, int HEIGHT) {
        if (hEdit == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hEdit, NULL, 0, 0,
            WIDTH, HEIGHT,
            SWP_NOMOVE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_FONT(const wchar_t* NAME, int WIDTH, int HEIGHT) {
        if (hEdit == NULL) {
            return false;
        }
    
        HFONT NEW_FONT = CreateFontW(
            HEIGHT, WIDTH,
            0, 0,
            FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH,
            NAME
        );
    
        if (NEW_FONT == NULL) {
            return false;
        }
    
        SendMessageW(
            hEdit,
            WM_SETFONT,
            (WPARAM)NEW_FONT,
            TRUE
        );
    
        if (hFont != NULL) {
            DeleteObject(hFont);
        }
    
        hFont = NEW_FONT;
    
        return true;
    }
    bool SET_COLOR(int R, int G, int B) {
        if (hEdit == NULL) {
            return false;
        }
    
        hColor = RGB(R, G, B);
        SWAPI_COLORS()[hEdit] = hColor;
    
        return true;
    }
    bool SET_BACKGROUND(int R, int G, int B) {
        if (hEdit == NULL) {
            return false;
        }

        HBRUSH NEW_BRUSH = CreateSolidBrush(RGB(R, G, B));

        if (NEW_BRUSH == NULL) {
            return false;
        }

        SWAPI_BACKGROUNDS()[hEdit] = NEW_BRUSH;

        if (hBackground != NULL) {
            DeleteObject(hBackground);
        }

        hBackground = NEW_BRUSH;

        InvalidateRect(hEdit, NULL, TRUE);

        return true;
    }
    bool ENABLE() {
        if(hEdit == NULL) {
            return false;
        }
        EnableWindow(hEdit, true);
        return true;
    }
    bool DISABLE() {
        if(hEdit == NULL) {
            return false;
        }
        EnableWindow(hEdit, false);
        return true;
    }
    HWND GET_HANDLE() {
        if(hEdit != NULL) {
            return hEdit;
        }
        return NULL;
    }
};

//Текст
class swTEXT {
private:
    HWND hText;
    HWND hWindow;
    HFONT hFont;
    COLORREF hColor;
    HBRUSH hBackground;
public:
    swTEXT(HWND hWindow) {
        this->hWindow = hWindow;
        this->hText = NULL;
        this->hFont = NULL;
        this->hColor = RGB(0, 0, 0);
        this->hBackground = NULL;
    }

    bool CREATE(const wchar_t *TEXT, int POSX, int POSY, int WIDTH, int HEIGHT, bool SHOW = true) {
        hText = CreateWindowExW(
            0, L"STATIC", TEXT,
            WS_CHILD | (SHOW ? WS_VISIBLE : 0),
            POSX, POSY, WIDTH, HEIGHT,
            hWindow, nullptr,
            (HINSTANCE)GetWindowLongPtr(hWindow, GWLP_HINSTANCE),
            nullptr
        );

        if (hText == NULL) {
            return false;
        }
        return true;
    }
    bool SET_TEXT(const wchar_t *TEXT) {
        if (hText == NULL) {
            return false;
        }

        if (!SetWindowTextW(hText, TEXT)) {
            return false;
        }
        return true;
    }
    std::wstring GET_TEXT() {
        if (hText == NULL || !IsWindow(hText)) {
            return L"";
        }

        int length = GetWindowTextLengthW(hText);
        wchar_t* buffer = new wchar_t[length + 1];

        GetWindowTextW(hText, buffer, length + 1);

        std::wstring GETED_TEXT(buffer);
        delete[] buffer;

        return GETED_TEXT;
    }
    bool CLEAR() {
        if (hText == NULL) {
            return false;
        }

        if (!SetWindowTextW(hText, L"")) {
            return false;
        }
        return true;
    }
    bool SET_POSITION(int POSX, int POSY) {
        if (hText == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hText, NULL, POSX, POSY,
            0, 0,
            SWP_NOSIZE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_SIZE(int WIDTH, int HEIGHT) {
        if (hText == NULL) {
            return false;
        }

        if (!SetWindowPos(
            hText, NULL, 0, 0,
            WIDTH, HEIGHT,
            SWP_NOMOVE | SWP_NOZORDER
        )) {
            return false;
        }

        return true;
    }
    bool SET_FONT(const wchar_t* NAME, int WIDTH, int HEIGHT) {
        if (hText == NULL) {
            return false;
        }
    
        HFONT NEW_FONT = CreateFontW(
            HEIGHT, WIDTH,
            0, 0,
            FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH,
            NAME
        );
    
        if (NEW_FONT == NULL) {
            return false;
        }
    
        SendMessageW(
            hText,
            WM_SETFONT,
            (WPARAM)NEW_FONT,
            TRUE
        );
    
        if (hText != NULL) {
            DeleteObject(hFont);
        }
    
        hFont = NEW_FONT;
    
        return true;
    }
    
    bool SET_COLOR(int R, int G, int B) {
        if (hText == NULL) {
            return false;
        }

        hColor = RGB(R, G, B);
        SWAPI_COLORS()[hText] = hColor;

        return true;
    }
    bool SET_BACKGROUND(int R, int G, int B) {
        if (hText == NULL) {
            return false;
        }

        HBRUSH NEW_BRUSH = CreateSolidBrush(RGB(R, G, B));

        if (NEW_BRUSH == NULL) {
            return false;
        }

        SWAPI_BACKGROUNDS()[hText] = NEW_BRUSH;

        if (hBackground != NULL) {
            DeleteObject(hBackground);
        }

        hBackground = NEW_BRUSH;

        InvalidateRect(hText, NULL, TRUE);

        return true;
    }
    bool ENABLE() {
        if(hText == NULL) {
            return false;
        }
        EnableWindow(hText, true);
        return true;
    }
    bool DISABLE() {
        if(hText == NULL) {
            return false;
        }
        EnableWindow(hText, false);
        return true;
    }
    HWND GET_HANDLE() {
        if (hText != NULL) {
            return hText;
        }
        return NULL;
    }
};

class swGRAPHICS {
private:
    ID2D1Factory* pFactory;
    HWND hWindow;
    HRESULT hResult;
    ID2D1HwndRenderTarget* pRenderTarget;
    ID2D1SolidColorBrush* pBrush;
public:
    swGRAPHICS(HWND hWindow) {
        this->pFactory = NULL;
        this->hWindow = hWindow;
        this->pRenderTarget = NULL;
        this->pBrush = NULL;
        hResult = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), NULL, (void**)&pFactory);
        if(FAILED(hResult)) {
            return;
        }
        hResult = pFactory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(), D2D1::HwndRenderTargetProperties(hWindow, D2D1::SizeU(800, 600)), &pRenderTarget);
        if(FAILED(hResult)) {
            MessageBoxW(NULL, L"Render Target creation failed", L"ERROR", MB_OK);
            return;
        }
        SWAPI_GRAPHICS()[hWindow] = this;
    }
    ~swGRAPHICS() {
        SWAPI_GRAPHICS().erase(hWindow);
        if(pRenderTarget != NULL) {
            pRenderTarget->Release();
        }

        if(pFactory != NULL) {
            pFactory->Release();
        }
    }
    bool BEGIN_DRAW() {
        if(pRenderTarget == NULL) {
            return false;
        }
        pRenderTarget->BeginDraw();
        return true;
    }
    bool CLEAR(D2D1_COLOR_F COLOR) {
        if(pRenderTarget == NULL) {
            return false;
        }
        pRenderTarget->Clear(COLOR);
        return true;
    }
    bool DRAW_LINE(float X1, float Y1, float X2, float Y2, D2D1_COLOR_F COLOR, float WIDTH) {
        if(pRenderTarget == NULL) {
            return false;
        }
        hResult = pRenderTarget->CreateSolidColorBrush(COLOR, &pBrush);
        if(FAILED(hResult)) {
            return false;
        }
        pRenderTarget->DrawLine(D2D1::Point2F(X1, Y1), D2D1::Point2F(X2, Y2), pBrush, WIDTH);
        pBrush->Release();
        return true;
    }
    bool END_DRAW() {
        if(pRenderTarget == NULL) {
            return false;
        }
        hResult = pRenderTarget->EndDraw();
        if(FAILED(hResult)) {
            return false;
        }
        return true;
    }
};

inline LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        case WM_COMMAND:
        {
            if (HIWORD(wParam) == BN_CLICKED)
            {
                HWND BUTTON = reinterpret_cast<HWND>(lParam);
                auto& EVENTS = SWAPI_EVENTS();
                auto EVENT = EVENTS.find(BUTTON);

                if (EVENT != EVENTS.end() && EVENT->second)
                {
                    SWAPI_EVENT FUNCTION = EVENT->second;
                    FUNCTION();
                    return 0;
                }
            }
            break;
        }

        case WM_PARENTNOTIFY:
        {
            if (LOWORD(wParam) == WM_DESTROY)
            {
                HWND BUTTON = reinterpret_cast<HWND>(lParam);
                SWAPI_EVENTS().erase(BUTTON);
            }
            break;
        }
        case WM_CTLCOLORSTATIC:
        {
            HDC hdc = (HDC)wParam;
            HWND hControl = (HWND)lParam;
        
            auto& COLORS = SWAPI_COLORS();
            auto COLOR = COLORS.find(hControl);
        
            if (COLOR != COLORS.end()) {
                SetTextColor(hdc, COLOR->second);
            }
        
            SetBkMode(hdc, TRANSPARENT);
        
            auto& BACKGROUNDS = SWAPI_BACKGROUNDS();
            auto BACKGROUND = BACKGROUNDS.find(hControl);
        
            if (BACKGROUND != BACKGROUNDS.end()) {
                return (LRESULT)BACKGROUND->second;
            }
        
            break;
        }

        case WM_CTLCOLOREDIT:
        {
            HDC hdc = (HDC)wParam;
            HWND hControl = (HWND)lParam;
        
            auto& COLORS = SWAPI_COLORS();
            auto COLOR = COLORS.find(hControl);
        
            if (COLOR != COLORS.end()) {
                SetTextColor(hdc, COLOR->second);
            }
        
            auto& BACKGROUNDS = SWAPI_BACKGROUNDS();
            auto BACKGROUND = BACKGROUNDS.find(hControl);
        
            if (BACKGROUND != BACKGROUNDS.end()) {
                LOGBRUSH BRUSH_INFO;
                if (GetObject(BACKGROUND->second, sizeof(BRUSH_INFO), &BRUSH_INFO)) {
                    SetBkColor(hdc, BRUSH_INFO.lbColor);
                }
                return (LRESULT)BACKGROUND->second;
            }
        
            break;
        }

        case WM_CTLCOLORBTN:
        {
            HDC hdc = (HDC)wParam;
            HWND hControl = (HWND)lParam;
        
            auto& COLORS = SWAPI_COLORS();
            auto COLOR = COLORS.find(hControl);
        
            if (COLOR != COLORS.end()) {
                SetTextColor(hdc, COLOR->second);
            }
        
            auto& BACKGROUNDS = SWAPI_BACKGROUNDS();
            auto BACKGROUND = BACKGROUNDS.find(hControl);
        
            if (BACKGROUND != BACKGROUNDS.end()) {
                return (LRESULT)BACKGROUND->second;
            }
        
            break;
        }
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT DRAW = (LPDRAWITEMSTRUCT)lParam;

            HWND hControl = DRAW->hwndItem;

            auto it = SWAPI_BACKGROUNDS().find(hControl);
            if (it != SWAPI_BACKGROUNDS().end()) {
                FillRect(DRAW->hDC, &DRAW->rcItem, it->second);
            } else {
                FillRect(DRAW->hDC, &DRAW->rcItem, GetSysColorBrush(COLOR_BTNFACE));
                DrawEdge(DRAW->hDC, &DRAW->rcItem, EDGE_RAISED, BF_RECT);
            }

            wchar_t TEXT[256];
            GetWindowTextW(hControl, TEXT, 256);

            SetBkMode(DRAW->hDC, TRANSPARENT);
            auto COLOR = SWAPI_COLORS().find(hControl);
            if (COLOR != SWAPI_COLORS().end()) {
                SetTextColor(DRAW->hDC, COLOR->second);
            } else {
                SetTextColor(DRAW->hDC, GetSysColor(COLOR_BTNTEXT));
            }

            DrawTextW(
                DRAW->hDC,
                TEXT,
                -1,
                &DRAW->rcItem,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE
            );

            return TRUE;
        }

        case WM_PAINT: {
            PAINTSTRUCT PS;
            BeginPaint(hwnd, &PS);

            auto& GRAPHICS = SWAPI_GRAPHICS();
            auto it = GRAPHICS.find(hwnd);

            if (it != GRAPHICS.end() && it->second != nullptr)
            {
                it->second->BEGIN_DRAW();
                it->second->END_DRAW();
            }
        
            EndPaint(hwnd, &PS);
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
