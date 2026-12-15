#include <windows.h>
#include <unordered_map>
#include <string>
#include <functional>

using SWAPI_EVENT = std::function<void()>;

inline std::unordered_map<HWND, SWAPI_EVENT>& SWAPI_EVENTS()
{
    static std::unordered_map<HWND, SWAPI_EVENT> EVENTS;
    return EVENTS;
}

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

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
#define PARAMS_SWAPI HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow

class swWINDOW{
private:
    HINSTANCE hInstance;
    HWND hWindow;
public:
    swWINDOW(HINSTANCE hInstance) {
        this->hInstance = hInstance;
        this->hWindow = NULL;
    }
    bool REGISTRATION(const wchar_t *CLASS_NAME) {
            WNDCLASSW wc = { };

            wc.lpfnWndProc   = WindowProc;
            wc.hInstance     = hInstance;
            wc.lpszClassName = CLASS_NAME;

            if (!RegisterClassW(&wc)) {
                return false;
            }

            return true;
    }
    bool CREATE(const wchar_t *CLASS_NAME, const wchar_t *TITLE, int POSX, int POSY, int WIDTH, int HEIGHT) {
        hWindow = CreateWindowExW(
            0,                             
            CLASS_NAME, TITLE,    
            WS_OVERLAPPEDWINDOW,            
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
    HWND GET_HANDLE() {
        if(hWindow != NULL) {
            return hWindow;
        }
        return NULL;
    }
};
class swBUTTON {
private:
    HWND hWindow;
    HWND hButton;
    bool isCheckbox;
public:
    swBUTTON(HWND hWindow) {
        this->hWindow = hWindow;
        this->hButton = NULL;
        this->isCheckbox = false;
    }    
    bool CREATE(int ID, const wchar_t *TITLE, int POSX, int POSY, int WIDTH, int HEIGHT,  bool SHOW = true) {
        hButton = CreateWindowW(
        L"BUTTON", TITLE,   
        WS_TABSTOP | (SHOW ? WS_VISIBLE : 0) | WS_CHILD | (isCheckbox ? BS_AUTOCHECKBOX : BS_DEFPUSHBUTTON), 
        POSX, POSY, WIDTH, HEIGHT,       
        hWindow, (HMENU)(INT_PTR)ID,      
        (HINSTANCE)GetWindowLongPtr(hWindow, GWLP_HINSTANCE), 
        NULL);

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
    HWND GET_HANDLE() {
        if(hButton != NULL) {
            return hButton;
        }
        return NULL;
    }
};
class swEDIT {
private:
    HWND hEdit;
    HWND hWindow;
    HINSTANCE hInstance;
public:
    swEDIT(HWND hWindow, HINSTANCE hInstance) {
        this->hWindow = hWindow;
        this->hInstance = hInstance;
        this->hEdit = NULL;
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
    HWND GET_HANDLE() {
        if(hEdit != NULL) {
            return hEdit;
        }
        return NULL;
    }
};
class swTEXT {
private:
    HWND hText;
    HWND hWindow;
public:
    swTEXT(HWND hWindow) {
        this->hWindow = hWindow;
        this->hText = NULL;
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
    HWND GET_HANDLE() {
        if (hText != NULL) {
            return hText;
        }
        return NULL;
    }
};
