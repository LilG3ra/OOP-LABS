#include "Toolbar.h"

void ToolbarManager::OnCreate(HWND hWnd) {
    INITCOMMONCONTROLSEX ic = { sizeof(ic), ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES };
    InitCommonControlsEx(&ic);
    const int ids[] = { IDM_POINT, IDM_LINE, IDM_RECT,
        IDM_ELLIPSE, IDM_LINEOO, IDM_CUBE, IDM_TABLE };
    TBBUTTON buttons[7] = {};
    for (int i = 0; i < 7; ++i) {
        buttons[i].iBitmap = i;
        buttons[i].idCommand = ids[i];
        buttons[i].fsState = TBSTATE_ENABLED;
        buttons[i].fsStyle = i < 6 ? BTNS_CHECKGROUP : BTNS_BUTTON;
    }
    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(
        GetWindowLongPtr(hWnd, GWLP_HINSTANCE));
    hwndToolbar = CreateToolbarEx(hWnd,
        WS_CHILD | WS_VISIBLE | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_MY_TOOLBAR, 7, hInst, IDB_BITMAP1,
        buttons, 7, 16, 16, 16, 16, sizeof(TBBUTTON));
    if (hwndToolbar)
        SendMessage(hwndToolbar, CCM_SETUNICODEFORMAT, TRUE, 0);
    OnSize();
}

void ToolbarManager::OnSize() {
    if (hwndToolbar)
        SendMessage(hwndToolbar, TB_AUTOSIZE, 0, 0);
}

void ToolbarManager::OnNotify(LPARAM lParam) {
    auto hdr = reinterpret_cast<LPNMHDR>(lParam);
    if (hdr->code != TTN_GETDISPINFOW) return;
    auto tip = reinterpret_cast<NMTTDISPINFOW*>(lParam);
    switch (hdr->idFrom) {
    case IDM_POINT:    lstrcpyW(tip->szText, L"Крапка"); break;
    case IDM_LINE:     lstrcpyW(tip->szText, L"Лінія"); break;
    case IDM_RECT:     lstrcpyW(tip->szText, L"Прямокутник"); break;
    case IDM_ELLIPSE:  lstrcpyW(tip->szText, L"Еліпс"); break;
    case IDM_LINEOO:   lstrcpyW(tip->szText, L"Лінія з кружечками"); break;
    case IDM_CUBE:     lstrcpyW(tip->szText, L"Каркас куба"); break;
    case IDM_TABLE:    lstrcpyW(tip->szText, L"Таблиця об’єктів"); break;
    }
}

void ToolbarManager::PressButton(int cmdId) {
    if (!hwndToolbar) return;
    const int ids[] = { IDM_POINT, IDM_LINE, IDM_RECT,
        IDM_ELLIPSE, IDM_LINEOO, IDM_CUBE };
    for (int id : ids)
        SendMessage(hwndToolbar, TB_CHECKBUTTON, id,
            MAKELONG(id == cmdId, 0));
}
