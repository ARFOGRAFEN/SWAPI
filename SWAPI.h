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
    void REGISTRATION(const wchar_t *CLASS_NAME) {
            WNDCLASSW wc = { };

            wc.lpfnWndProc   = WindowProc;
            wc.hInstance     = hInstance;
            wc.lpszClassName = CLASS_NAME;

            RegisterClassW(&wc);
    }
    void CREATE(const wchar_t *CLASS_NAME, const wchar_t *TITLE, int POSX, int POSY, int WIDTH, int HEIGHT) {
        hWindow = CreateWindowExW(
        0,                             
        CLASS_NAME, TITLE,    
        WS_OVERLAPPEDWINDOW,            
        POSX, POSY, WIDTH, HEIGHT,
        NULL, NULL,       
        hInstance,  
        NULL        
        );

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
public:
    swBUTTON(HWND hWindow) {
        this->hWindow = hWindow;
        this->hButton = NULL;
    }
    void CREATE(int ID, const wchar_t *TITLE, int POSX, int POSY, int WIDTH, int HEIGHT) {
        hButton = CreateWindowW(
        L"BUTTON", TITLE,   
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        POSX, POSY, WIDTH, HEIGHT,       
        hWindow, (HMENU)(INT_PTR)ID,      
        (HINSTANCE)GetWindowLongPtr(hWindow, GWLP_HINSTANCE), 
        NULL);  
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
    }
    void CREATE(int ID, const wchar_t *TEXT, int POSX, int POSY, int WIDTH, int HEIGHT) {
        hEdit = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"EDIT", TEXT,
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        POSX, POSY, WIDTH, HEIGHT,
        hWindow, (HMENU)(INT_PTR)ID, hInstance,
        nullptr);
    }
};
