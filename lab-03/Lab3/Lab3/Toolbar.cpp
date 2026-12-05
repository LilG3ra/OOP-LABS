#include "framework.h"
#include "Toolbar.h"

void ToolbarManager::OnCreate(HWND hWnd) {
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_BAR_CLASSES };
    InitCommonControlsEx(&icc);

    TBBUTTON buttons[4] = {};
    const UINT ids[] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE };
    for (int i = 0; i < 4; ++i) {
        buttons[i].iBitmap = i;
        buttons[i].idCommand = ids[i];
        buttons[i].fsState = TBSTATE_ENABLED;
        buttons[i].fsStyle = TBSTYLE_CHECKGROUP;
    }

    HINSTANCE instance =
        (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    hwndToolbar = CreateToolbarEx(hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS |
        CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_MY_TOOLBAR, 4, instance, IDB_BITMAP1,
        buttons, 4, 16, 16, 16, 16, sizeof(TBBUTTON));

    if (hwndToolbar) {
        SendMessage(hwndToolbar, TB_SETUNICODEFORMAT, TRUE, 0);
        SendMessage(hwndToolbar, TB_AUTOSIZE, 0, 0);
        PressButton(IDM_POINT);
    }
}

void ToolbarManager::OnSize(HWND) {
    if (hwndToolbar)
        SendMessage(hwndToolbar, TB_AUTOSIZE, 0, 0);
}

void ToolbarManager::OnNotify(LPARAM lParam) {
    if (!lParam) return;
    LPNMHDR hdr = (LPNMHDR)lParam;
    if (hdr->code != TTN_GETDISPINFOW) return;
    NMTTDISPINFOW* tip = (NMTTDISPINFOW*)lParam;

    switch (hdr->idFrom) {
    case IDM_POINT:
        lstrcpyW(tip->szText, L"Крапка");
        break;
    case IDM_LINE:
        lstrcpyW(tip->szText, L"Лінія");
        break;
    case IDM_RECT:
        lstrcpyW(tip->szText, L"Прямокутник");
        break;
    case IDM_ELLIPSE:
        lstrcpyW(tip->szText, L"Еліпс");
        break;
    }
}

void ToolbarManager::PressButton(UINT cmdId) {
    if (!hwndToolbar) return;
    const UINT ids[] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE };
    for (UINT id : ids) {
        if (id != cmdId)
            SendMessage(hwndToolbar, TB_CHECKBUTTON, id, MAKELPARAM(FALSE, 0));
    }
    SendMessage(hwndToolbar, TB_CHECKBUTTON, cmdId, MAKELPARAM(TRUE, 0));
}
