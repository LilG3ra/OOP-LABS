#include "framework.h"
#include "Lab5.h"
#include "Resource.h"
#include "MyEditor.h"
#include "Toolbar.h"
#include "PointShape.h"
#include "LineShape.h"
#include "RectShape.h"
#include "EllipseShape.h"
#include "LineOOShape.h"
#include "CubeShape.h"
#include <windowsx.h>

HINSTANCE hInst;
ToolbarManager toolbar;
int currentMode = IDM_POINT;

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM) {
    if (message == WM_INITDIALOG) return TRUE;
    if (message == WM_COMMAND &&
        (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)) {
        EndDialog(hDlg, LOWORD(wParam));
        return TRUE;
    }
    if (message == WM_CLOSE) {
        EndDialog(hDlg, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}

void SelectMode(HWND hWnd, int id) {
    auto& editor = MyEditor::getInstance();
    Shape* shape = nullptr;
    switch (id) {
    case IDM_POINT:   shape = new PointShape; break;
    case IDM_LINE:    shape = new LineShape; break;
    case IDM_RECT:    shape = new RectShape; break;
    case IDM_ELLIPSE: shape = new EllipseShape; break;
    case IDM_LINEOO:  shape = new LineOOShape; break;
    case IDM_CUBE:    shape = new CubeShape; break;
    }
    if (!shape) return;
    editor.OnCancel(hWnd);
    editor.Start(shape);
    currentMode = id;
    toolbar.PressButton(id);
    HMENU objects = GetSubMenu(GetMenu(hWnd), 1);
    CheckMenuRadioItem(objects, IDM_POINT, IDM_CUBE, id, MF_BYCOMMAND);
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow) {
    hInst = hInstance;
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_LAB5));
    wc.hIconSm = LoadIcon(hInst, MAKEINTRESOURCE(IDI_SMALL));
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB5);
    wc.lpszClassName = L"LAB5";
    if (!RegisterClassExW(&wc)) return 0;

    HWND hWnd = CreateWindowW(L"LAB5", L"Lab5",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 1000, 700,
        nullptr, nullptr, hInst, nullptr);
    if (!hWnd) return 0;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    HACCEL accel = LoadAccelerators(hInst, MAKEINTRESOURCE(IDC_LAB5));
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        HWND dlg = MyEditor::getInstance().Table().GetWindow();
        if (dlg && IsDialogMessageW(dlg, &msg)) continue;
        if (!TranslateAccelerator(msg.hwnd, accel, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    auto& editor = MyEditor::getInstance();
    switch (message) {
    case WM_CREATE:
        toolbar.OnCreate(hWnd);
        SelectMode(hWnd, IDM_POINT);
        return 0;
    case WM_SIZE:
        toolbar.OnSize();
        return 0;
    case WM_NOTIFY:
        toolbar.OnNotify(lParam);
        return 0;
    case WM_INITMENUPOPUP:
        if (reinterpret_cast<HMENU>(wParam) == GetSubMenu(GetMenu(hWnd), 1))
            CheckMenuRadioItem(reinterpret_cast<HMENU>(wParam),
                IDM_POINT, IDM_CUBE, currentMode, MF_BYCOMMAND);
        CheckMenuItem(GetMenu(hWnd), IDM_TABLE, MF_BYCOMMAND |
            (editor.Table().IsWindowOpen() ? MF_CHECKED : MF_UNCHECKED));
        return 0;
    case WM_LBUTTONDOWN:
        editor.OnLButtonDown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_LBUTTONUP:
        editor.OnLButtonUp(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_CAPTURECHANGED:
        if (reinterpret_cast<HWND>(lParam) != hWnd) editor.OnCancel(hWnd);
        return 0;
    case WM_CANCELMODE:
        editor.OnCancel(hWnd);
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) editor.OnCancel(hWnd);
        return 0;
    case WM_PAINT:
        editor.OnPaint(hWnd);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_POINT: case IDM_LINE: case IDM_RECT:
        case IDM_ELLIPSE: case IDM_LINEOO: case IDM_CUBE:
            SelectMode(hWnd, LOWORD(wParam));
            return 0;
        case IDM_TABLE:
            editor.OnCancel(hWnd);
            editor.Table().Toggle(hInst, hWnd);
            return 0;
        case IDM_ABOUT:
            editor.OnCancel(hWnd);
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            return 0;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            return 0;
        }
        break;
    case WM_DESTROY:
        editor.OnCancel(hWnd);
        editor.Table().Hide();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}
