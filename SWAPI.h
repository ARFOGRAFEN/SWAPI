#include <windows.h>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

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
                DWORD ERROR_CODE = GetLastError();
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
            DWORD ERROR_CODE = GetLastError();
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
            DWORD ERROR_CODE = GetLastError();
            return false;
        }
        return true;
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
            DWORD ERROR_CODE = GetLastError();
            return false;
        }
        return true;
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
            DWORD ERROR_CODE = GetLastError();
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
