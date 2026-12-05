#include "my_table.h"
#include "my_table_resource.h"
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

MyTable::~MyTable() {
    Hide();
}

INT_PTR CALLBACK MyTable::DialogProc(
    HWND dlg, UINT message, WPARAM wParam, LPARAM lParam) {
    MyTable* self = reinterpret_cast<MyTable*>(
        GetWindowLongPtrW(dlg, DWLP_USER));
    if (message == WM_INITDIALOG) {
        self = reinterpret_cast<MyTable*>(lParam);
        SetWindowLongPtrW(dlg, DWLP_USER,
            reinterpret_cast<LONG_PTR>(self));
        self->hDlg = dlg;
        self->InitList();
        return TRUE;
    }
    if (!self) return FALSE;

    switch (message) {
    case WM_COMMAND:
        if (LOWORD(wParam) == IDCANCEL || LOWORD(wParam) == IDOK) {
            self->Hide();
            return TRUE;
        }
        break;
    case WM_CLOSE:
        self->Hide();
        return TRUE;
    case WM_DESTROY:
        self->hDlg = nullptr;
        return TRUE;
    }
    return FALSE;
}

void MyTable::InitList() {
    HWND list = GetDlgItem(hDlg, IDC_TABLE_LIST);
    ListView_SetExtendedListViewStyle(list,
        LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

    const wchar_t* headers[] = { L"Назва", L"x1", L"y1", L"x2", L"y2" };
    RECT client = {};
    GetClientRect(list, &client);
    const int width = client.right - GetSystemMetrics(SM_CXVSCROLL);
    const int widths[] = {
        width * 44 / 100, width * 14 / 100,
        width * 14 / 100, width * 14 / 100,
        width * 14 / 100
    };

    for (int i = 0; i < 5; ++i) {
        LVCOLUMNW col = {};
        col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
        col.pszText = const_cast<wchar_t*>(headers[i]);
        col.cx = widths[i];
        col.fmt = i == 0 ? LVCFMT_LEFT : LVCFMT_RIGHT;
        ListView_InsertColumn(list, i, &col);
    }

    for (std::size_t i = 0; i < rows.size(); ++i)
        InsertRow(rows[i], static_cast<int>(i));
}

void MyTable::InsertRow(const Row& row, int index) {
    HWND list = GetDlgItem(hDlg, IDC_TABLE_LIST);
    LVITEMW item = {};
    item.mask = LVIF_TEXT;
    item.iItem = index;
    item.pszText = const_cast<wchar_t*>(row.name.c_str());
    const int pos = ListView_InsertItem(list, &item);
    if (pos < 0) return;

    const long coords[] = { row.x1, row.y1, row.x2, row.y2 };
    for (int i = 0; i < 4; ++i) {
        std::wstring value = std::to_wstring(coords[i]);
        ListView_SetItemText(list, pos, i + 1, value.data());
    }
    ListView_EnsureVisible(list, pos, FALSE);
}

void MyTable::Show(HINSTANCE hInst, HWND parent) {
    if (hDlg) {
        SetForegroundWindow(hDlg);
        return;
    }
    INITCOMMONCONTROLSEX controls = { sizeof(controls), ICC_LISTVIEW_CLASSES };
    InitCommonControlsEx(&controls);
    HWND dlg = CreateDialogParamW(hInst,
        MAKEINTRESOURCEW(IDD_TABLE_DLG), parent, DialogProc,
        reinterpret_cast<LPARAM>(this));
    if (dlg) ShowWindow(dlg, SW_SHOW);
    else MessageBoxW(parent, L"Не вдалося відкрити таблицю.",
        L"Lab5", MB_OK | MB_ICONERROR);
}

void MyTable::Hide() {
    if (hDlg) DestroyWindow(hDlg);
}

void MyTable::Toggle(HINSTANCE hInst, HWND parent) {
    if (IsWindowOpen()) Hide();
    else Show(hInst, parent);
}

void MyTable::Add(const wchar_t* name, long x1, long y1,
    long x2, long y2) {
    rows.push_back({ name, x1, y1, x2, y2 });
    if (hDlg) InsertRow(rows.back(), static_cast<int>(rows.size() - 1));
}
