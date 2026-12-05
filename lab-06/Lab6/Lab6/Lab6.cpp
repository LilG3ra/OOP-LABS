#define NOMINMAX
#include "framework.h"
#include "Lab6.h"
#include "Resource.h"
#include <algorithm>
#include <cstdio>
#include <initializer_list>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string>

constexpr UINT WM_READ_VECTOR = WM_USER + 200;
constexpr int MAX_POINTS = 1000;
HINSTANCE hInst;
HWND hObject2 = nullptr, hObject3 = nullptr;
int n = 10;
double minVal = 1.0, maxVal = 15.0;

// Перевіряємо весь введений рядок, а не тільки його початок.
template<class T>
bool ReadNumber(HWND dlg, int id, T& result) {
    wchar_t text[128]{};
    if (GetWindowTextLengthW(GetDlgItem(dlg, id)) >= 127) return false;
    GetDlgItemTextW(dlg, id, text, 128);
    std::wstring value(text);
    std::replace(value.begin(), value.end(), L',', L'.');
    std::wistringstream in(value);
    in.imbue(std::locale::classic());
    if (!(in >> result)) return false;
    in >> std::ws;
    return in.eof();
}

void Error(HWND owner, LPCWSTR text) {
    MessageBoxW(owner, text, L"Помилка", MB_OK | MB_ICONERROR);
}

// Якщо програма вже працює, використовуємо її вікно.
HWND FindOrStart(LPCWSTR cls, LPCWSTR exe) {
    HWND wnd = FindWindowW(cls, nullptr);
    if (wnd) return wnd;
    wchar_t path[32768]{};
    DWORD len = GetModuleFileNameW(nullptr, path, 32768);
    if (!len || len >= 32768) return nullptr;
    std::wstring dir(path, len);
    size_t slash = dir.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return nullptr;
    dir.resize(slash + 1);
    std::wstring full = dir + exe;
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(full.c_str(), nullptr, nullptr, nullptr, FALSE,
        0, nullptr, dir.c_str(), &si, &pi)) return nullptr;
    CloseHandle(pi.hThread);

    // Очікуємо появи вікна, але не довше п'яти секунд.
    ULONGLONG start = GetTickCount64();
    do {
        wnd = FindWindowW(cls, nullptr);
        if (wnd || WaitForSingleObject(pi.hProcess, 50) == WAIT_OBJECT_0)
            break;
    } while (GetTickCount64() - start < 5000);
    CloseHandle(pi.hProcess);
    return wnd;
}

void ArrangeWindows(HWND manager) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(manager,
        MONITOR_DEFAULTTONEAREST), &mi)) return;
    RECT r = mi.rcWork;
    int w = r.right - r.left, h = r.bottom - r.top;
    int half = w / 2;
    int topHeight = h * 3 / 4;
    ShowWindow(hObject2, SW_RESTORE);
    ShowWindow(hObject3, SW_RESTORE);
    ShowWindow(manager, SW_RESTORE);
    MoveWindow(hObject2, r.left, r.top, half, topHeight, TRUE);
    MoveWindow(hObject3, r.left + half, r.top,
        w - half, topHeight, TRUE);
    MoveWindow(manager, r.left, r.top + topHeight,
        half, h - topHeight, TRUE);
    SetForegroundWindow(manager);
}

INT_PTR CALLBACK ParamDlg(HWND dlg, UINT msg, WPARAM wp, LPARAM) {
    if (msg == WM_INITDIALOG) {
        SetDlgItemInt(dlg, IDC_EDIT_N, n, FALSE);
        wchar_t buf[64];
        swprintf_s(buf, L"%.15g", minVal);
        SetDlgItemTextW(dlg, IDC_EDIT_MIN, buf);
        swprintf_s(buf, L"%.15g", maxVal);
        SetDlgItemTextW(dlg, IDC_EDIT_MAX, buf);
        return TRUE;
    }
    if (msg == WM_COMMAND && LOWORD(wp) == IDOK) {
        int count;
        double lo, hi;
        if (!ReadNumber(dlg, IDC_EDIT_N, count) ||
            !ReadNumber(dlg, IDC_EDIT_MIN, lo) ||
            !ReadNumber(dlg, IDC_EDIT_MAX, hi) ||
            count < 1 || count > MAX_POINTS ||
            !std::isfinite(lo) || !std::isfinite(hi) ||
            lo < -1e9 || hi > 1e9 || lo > hi) {
            Error(dlg, L"Введіть n від 1 до 1000 та числа Min <= Max "
                       L"у межах від -1e9 до 1e9.");
            return TRUE;
        }
        n = count; minVal = lo; maxVal = hi;
        EndDialog(dlg, IDOK);
        return TRUE;
    }
    if (msg == WM_CLOSE || (msg == WM_COMMAND && LOWORD(wp) == IDCANCEL)) {
        EndDialog(dlg, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}

INT_PTR CALLBACK AboutDlg(HWND dlg, UINT msg, WPARAM wp, LPARAM) {
    if (msg == WM_INITDIALOG) return TRUE;
    if (msg == WM_CLOSE || (msg == WM_COMMAND &&
        (LOWORD(wp) == IDOK || LOWORD(wp) == IDCANCEL))) {
        EndDialog(dlg, IDOK);
        return TRUE;
    }
    return FALSE;
}

void RunSession(HWND wnd) {
    hObject2 = FindOrStart(L"OBJECT2_CLASS", L"Object2.exe");
    hObject3 = FindOrStart(L"OBJECT3_CLASS", L"Object3.exe");
    if (!hObject2 || !hObject3) {
        Error(wnd, L"Не вдалося запустити Object2 або Object3.");
        return;
    }
    ArrangeWindows(wnd);

    // Передаємо параметри через WM_COPYDATA.
    std::wostringstream out;
    out.imbue(std::locale::classic());
    out << n << L' ' << std::setprecision(17)
        << minVal << L' ' << maxVal;
    std::wstring text = out.str();
    COPYDATASTRUCT cds{1,
        static_cast<DWORD>((text.size() + 1) * sizeof(wchar_t)),
        text.data()};
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(hObject2, WM_COPYDATA,
        reinterpret_cast<WPARAM>(wnd), reinterpret_cast<LPARAM>(&cds),
        SMTO_ABORTIFHUNG | SMTO_BLOCK, 5000, &result) || !result) {
        Error(wnd, L"Object2 не зміг створити вектор або записати дані.");
        return;
    }

    // Після підтвердження запису просимо Object3 прочитати буфер.
    result = 0;
    if (!SendMessageTimeoutW(hObject3, WM_READ_VECTOR, n, 0,
        SMTO_ABORTIFHUNG | SMTO_BLOCK, 5000, &result) || !result)
        Error(wnd, L"Object3 не зміг прочитати вектор.");
}

LRESULT CALLBACK WndProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDM_WORK:
            if (DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_PARAM_DLG),
                wnd, ParamDlg) == IDOK) RunSession(wnd);
            return 0;
        case IDM_ABOUT:
            DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_ABOUTBOX),
                wnd, AboutDlg);
            return 0;
        case IDM_EXIT:
            DestroyWindow(wnd);
            return 0;
        }
        break;
    case WM_DESTROY:
        // Знаходимо також вікна, відкриті до запуску менеджера.
        for (LPCWSTR cls : {L"OBJECT2_CLASS", L"OBJECT3_CLASS"}) {
            HWND obj = FindWindowW(cls, nullptr);
            if (obj) PostMessageW(obj, WM_CLOSE, 0, 0);
        }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

int APIENTRY wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int show) {
    hInst = inst;
    WNDCLASSEXW wc{sizeof(WNDCLASSEXW)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(IDI_LAB6));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB6);
    wc.lpszClassName = L"LAB6_CLASS";
    if (!RegisterClassExW(&wc)) return 1;
    HWND wnd = CreateWindowW(wc.lpszClassName, L"Лабораторна 6 - Менеджер",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 480, 180,
        nullptr, nullptr, inst, nullptr);
    if (!wnd) return 1;
    ShowWindow(wnd, show);
    UpdateWindow(wnd);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
