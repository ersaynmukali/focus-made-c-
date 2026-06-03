#include <windows.h>
#include <vector>
#include <string>
#include <tlhelp32.h>

HWND hHour, hMin, hBtnStart, hBtnStop;
bool is_running = false;
std::vector<std::string> blacklist = {"steam.exe", "Discord.exe", "cs2.exe", "Deadlock.exe"};

void kill_processes() {
    HANDLE hSnapShot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pEntry;
    pEntry.dwSize = sizeof(pEntry);
    if (Process32First(hSnapShot, &pEntry)) {
        do {
            for (const auto& app : blacklist) {
                if (std::string(pEntry.szExeFile) == app) {
                    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, 0, pEntry.th32ProcessID);
                    if (hProcess) { TerminateProcess(hProcess, 9); CloseHandle(hProcess); }
                }
            }
        } while (Process32Next(hSnapShot, &pEntry));
    }
    CloseHandle(hSnapShot);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    
    if (uMsg == WM_COMMAND) {
        
        if ((HWND)lParam == hBtnStart) {
            is_running = true;
            char bufH[5], bufM[5];
            GetWindowText(hHour, bufH, 5);
            GetWindowText(hMin, bufM, 5);
            int stopH = atoi(bufH);
            int stopM = atoi(bufM);
            
            MessageBoxW(hwnd, L"Блокировка запущена! Программа работает в фоне.", L"Focus Mode", MB_OK);
            ShowWindow(hwnd, SW_HIDE); 

            while (is_running) {
                SYSTEMTIME st;
                GetLocalTime(&st);
                if (st.wHour == stopH && st.wMinute >= stopM) break;
                
                kill_processes();
                
                
                MSG msg;
                while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
                    TranslateMessage(&msg);
                    DispatchMessage(&msg);
                }
                Sleep(2000); 
            }
            is_running = false;
            ShowWindow(hwnd, SW_SHOW);
            MessageBoxW(hwnd, L"Время вышло или работа остановлена!", L"Focus Mode", MB_OK);
        }
        
        
        if ((HWND)lParam == hBtnStop) {
            PostQuitMessage(0);
        }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"FocusClass";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(L"FocusClass", L"ALT Focus Tool", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 400, 400, 350, 250, 0, 0, hInst, 0);
    
    CreateWindowW(L"STATIC", L"Час завершения (0-23):", WS_VISIBLE | WS_CHILD, 20, 20, 250, 20, hwnd, 0, hInst, 0);
    hHour = CreateWindowW(L"EDIT", L"23", WS_VISIBLE | WS_CHILD | WS_BORDER, 20, 45, 50, 25, hwnd, 0, hInst, 0);
    
    CreateWindowW(L"STATIC", L"Минуты (0-59):", WS_VISIBLE | WS_CHILD, 20, 80, 250, 20, hwnd, 0, hInst, 0);
    hMin = CreateWindowW(L"EDIT", L"00", WS_VISIBLE | WS_CHILD | WS_BORDER, 20, 105, 50, 25, hwnd, 0, hInst, 0);
    
    hBtnStart = CreateWindowW(L"BUTTON", L"ЗАПУСТИТЬ", WS_VISIBLE | WS_CHILD, 20, 145, 130, 40, hwnd, 0, hInst, 0);
    hBtnStop = CreateWindowW(L"BUTTON", L"ВЫКЛЮЧИТЬ", WS_VISIBLE | WS_CHILD, 160, 145, 130, 40, hwnd, 0, hInst, 0);

    MSG msg;
    while (GetMessage(&msg, 0, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    return 0;
}