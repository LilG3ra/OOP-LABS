#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <locale>
#include <random>
#include <sstream>
#include <string>
#include <vector>

std::vector<double> values;
HWND hList = nullptr;
std::mt19937 generator(std::random_device{}());

// Записуємо вектор у текстовому форматі без втрати точності.
bool PutVectorToClipboard(HWND wnd, const std::vector<double>& vec) {
    std::wostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(17);
    for (double v : vec) out << v << L"\r\n";
    std::wstring text = out.str();
    SIZE_T bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!mem) return false;
    void* dest = GlobalLock(mem);
    if (!dest) { GlobalFree(mem); return false; }
    std::memcpy(dest, text.c_str(), bytes);
    GlobalUnlock(mem);
    bool opened = false;
    for (int i = 0; i < 20 && !opened; ++i) {
        opened = OpenClipboard(wnd) != FALSE;
        if (!opened) Sleep(25);
    }
    if (!opened) { GlobalFree(mem); return false; }
    bool ok = EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, mem);
    CloseClipboard();
    if (!ok) GlobalFree(mem);
    return ok;
}

// Відображаємо по три елементи в рядку, з прокручуванням.
void ShowValues() {
    SendMessageW(hList, LB_RESETCONTENT, 0, 0);
    SendMessageW(hList, LB_ADDSTRING, 0,
        reinterpret_cast<LPARAM>(L"Індекс / значення"));
    for (size_t i = 0; i < values.size(); i += 3) {
        std::wostringstream row;
        row.imbue(std::locale::classic());
        row << std::setprecision(8);
        for (size_t j = i; j < values.size() && j < i + 3; ++j)
            row << L'[' << std::setw(3) << j << L"] "
                << std::setw(15) << values[j] << L"  ";
        std::wstring text = row.str();
        SendMessageW(hList, LB_ADDSTRING, 0,
            reinterpret_cast<LPARAM>(text.c_str()));
    }
    HDC dc = GetDC(hList);
    if (dc) {
        HGDIOBJ old = SelectObject(dc, GetStockObject(ANSI_FIXED_FONT));
        SIZE size{};
        const std::wstring sample(70, L'0');
        GetTextExtentPoint32W(dc, sample.c_str(),
            static_cast<int>(sample.size()), &size);
        SelectObject(dc, old);
        ReleaseDC(hList, dc);
        SendMessageW(hList, LB_SETHORIZONTALEXTENT, size.cx + 20, 0);
    }
}

LRESULT CALLBACK WndProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        hList = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", nullptr,
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
            LBS_NOINTEGRALHEIGHT, 8, 8, 400, 250, wnd,
            reinterpret_cast<HMENU>(101),
            reinterpret_cast<LPCREATESTRUCTW>(lp)->hInstance, nullptr);
        if (!hList) return -1;
        SendMessageW(hList, WM_SETFONT,
            reinterpret_cast<WPARAM>(GetStockObject(ANSI_FIXED_FONT)), TRUE);
        return 0;
    case WM_SIZE:
        if (hList) MoveWindow(hList, 8, 8,
            std::max(0, static_cast<int>(LOWORD(lp)) - 16),
            std::max(0, static_cast<int>(HIWORD(lp)) - 16), TRUE);
        return 0;
    case WM_COPYDATA: {
        const auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lp);
        if (!cds || cds->dwData != 1 || !cds->lpData ||
            cds->cbData < sizeof(wchar_t) || cds->cbData > 2048 ||
            cds->cbData % sizeof(wchar_t)) return FALSE;
        const auto* text = static_cast<const wchar_t*>(cds->lpData);
        size_t length = cds->cbData / sizeof(wchar_t);
        if (text[length - 1] != L'\0') return FALSE;
        std::wistringstream in(std::wstring(text, length - 1));
        in.imbue(std::locale::classic());
        int n;
        double lo, hi;
        if (!(in >> n >> lo >> hi)) return FALSE;
        in >> std::ws;
        if (!in.eof() || n < 1 || n > 1000 ||
            !std::isfinite(lo) || !std::isfinite(hi) ||
            lo < -1e9 || hi > 1e9 || lo > hi) return FALSE;

        std::vector<double> next;
        next.reserve(n);
        std::uniform_real_distribution<double> dist(lo, hi);
        for (int i = 0; i < n; ++i)
            next.push_back(lo == hi ? lo : dist(generator));
        if (!PutVectorToClipboard(wnd, next)) return FALSE;
        values.swap(next);
        ShowValues();
        return TRUE;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

int APIENTRY wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR, int show) {
    WNDCLASSEXW wc{sizeof(WNDCLASSEXW)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"OBJECT2_CLASS";
    if (!RegisterClassExW(&wc)) return 1;
    HWND wnd = CreateWindowW(wc.lpszClassName, L"Object2 - Генератор вектора",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 660, 400,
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
