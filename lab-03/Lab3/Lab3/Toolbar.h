#pragma once
#include <windows.h>
#include <commctrl.h>
#include "Resource.h"

#pragma comment(lib, "comctl32.lib")

class ToolbarManager {
private:
    HWND hwndToolbar = nullptr;
public:
    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(LPARAM lParam);
    void PressButton(UINT cmdId);
};
