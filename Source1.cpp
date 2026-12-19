#include <windows.h>
#include <string>
#include "MemoryManager.h"
using namespace std;

#ifdef _MSC_VER
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")   
#endif

MemoryManager mem(1000);    
HWND pidBox, sizeBox, list;   


int num(HWND box) {
    char t[32];
    GetWindowTextA(box, t, 32);
    return atoi(t);
}


HWND make(HWND parent, const char* type, const char* text, DWORD style,
    int x, int y, int w, int h, int id) {
    HWND c = CreateWindowA(type, text, WS_CHILD | WS_VISIBLE | style,
        x, y, w, h, parent, (HMENU)(INT_PTR)id, NULL, NULL);
    SendMessageA(c, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return c;
}


void refresh() {
    SendMessageA(list, LB_RESETCONTENT, 0, 0);
    for (const Block* b = mem.getHead(); b; b = b->next) {
        string who = b->free ? "FREE" : "P" + to_string(b->processId);
        string line = to_string(b->start) + " - " + to_string(b->start + b->size - 1)
            + "    " + who + "    (" + to_string(b->size) + ")";
        SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)line.c_str());
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        make(hwnd, "STATIC", "Process ID:", 0, 10, 14, 75, 20, 0);
        pidBox = make(hwnd, "EDIT", "", WS_BORDER | ES_NUMBER, 90, 10, 60, 22, 7);
        make(hwnd, "STATIC", "Size:", 0, 170, 14, 40, 20, 0);
        sizeBox = make(hwnd, "EDIT", "", WS_BORDER | ES_NUMBER, 210, 10, 60, 22, 8);

        make(hwnd, "BUTTON", "First Fit", BS_PUSHBUTTON, 10, 45, 95, 28, 1);
        make(hwnd, "BUTTON", "Best Fit", BS_PUSHBUTTON, 110, 45, 95, 28, 2);
        make(hwnd, "BUTTON", "Worst Fit", BS_PUSHBUTTON, 210, 45, 95, 28, 3);
        make(hwnd, "BUTTON", "Release", BS_PUSHBUTTON, 310, 45, 95, 28, 4);
        make(hwnd, "BUTTON", "Save", BS_PUSHBUTTON, 10, 80, 95, 28, 5);
        make(hwnd, "BUTTON", "Load", BS_PUSHBUTTON, 110, 80, 95, 28, 6);

        list = make(hwnd, "LISTBOX", "", WS_BORDER | WS_VSCROLL, 10, 120, 395, 200, 9);
        refresh();
        return 0;
    }

    if (msg == WM_COMMAND) {              
        int id = LOWORD(wParam);
        int pid = num(pidBox);
        int size = num(sizeBox);
        bool ok = true;

        if (id >= 1 && id <= 3) {      
            if (pid <= 0 || size <= 0)  ok = false;
            else if (id == 1)           ok = mem.allocateFirstFit(pid, size);
            else if (id == 2)           ok = mem.allocateBestFit(pid, size);
            else                        ok = mem.allocateWorstFit(pid, size);
        }
        if (id == 4) ok = mem.deallocate(pid);
        if (id == 5) ok = mem.saveToFile("memory_state.txt");
        if (id == 6) ok = mem.loadFromFile("memory_state.txt");

        if (!ok) MessageBoxA(hwnd, "Operation failed", "Error", MB_OK);
        refresh();
        return 0;
    }

    if (msg == WM_DESTROY) {             
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "MemWin";
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("MemWin", "Memory Simulator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        200, 200, 440, 400, NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, nShow);

    MSG m;
    while (GetMessageA(&m, NULL, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    return 0;
}
