#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

constexpr UINT WM_READ_VECTOR = WM_USER + 200;
std::vector<double> values;

// Зчитуємо дані з буфера та перевіряємо кількість елементів.
bool GetVectorFromClipboard(HWND wnd, size_t expected) {
    bool opened = false;
    for (int i = 0; i < 20 && !opened; ++i) {
        opened = OpenClipboard(wnd) != FALSE;
        if (!opened) Sleep(25);
    }
    if (!opened) return false;
    std::wstring text;
    HGLOBAL mem = GetClipboardData(CF_UNICODETEXT);
    if (mem) {
        SIZE_T length = GlobalSize(mem) / sizeof(wchar_t);
        const auto* p = static_cast<const wchar_t*>(GlobalLock(mem));
        if (p) {
            if (length && length <= 65536) {
                const auto* end = std::find(p, p + length, L'\0');
                if (end != p + length) text.assign(p, end);
            }
            GlobalUnlock(mem);
        }
    }
    CloseClipboard();

    std::wistringstream in(text);
    in.imbue(std::locale::classic());
    std::vector<double> next;
    double v;
    while (in >> v) {
        if (!std::isfinite(v) || next.size() >= expected) return false;
        next.push_back(v);
    }
    // Повторно перевіряємо, що після чисел немає сторонніх символів.
    std::wistringstream check(text);
    check.imbue(std::locale::classic());
    for (size_t i = 0; i < expected; ++i)
        if (!(check >> v)) return false;
    check >> std::ws;
    if (!check.eof() || next.size() != expected) return false;
    values.swap(next);
    return true;
}

void Print(HDC dc, int x, int y, const std::wstring& s) {
    TextOutW(dc, x, y, s.c_str(), static_cast<int>(s.size()));
}

std::wstring Format(double value) {
    std::wostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(8) << value;
    return out.str();
}

// Будуємо графік за індексами, з підписами обох осей.
void DrawGraph(HDC dc, RECT rect) {
    SetBkMode(dc, TRANSPARENT);
    if (values.empty()) {
        Print(dc, 12, 12, L"Очікування даних від Lab6...");
        return;
    }
    int left = 120, top = 38;
    int right = rect.right - 24, bottom = rect.bottom - 55;
    if (right - left < 30 || bottom - top < 30) return;
    auto limits = std::minmax_element(values.begin(), values.end());
    double lo = *limits.first, hi = *limits.second;
    if (lo == hi) {
        double pad = std::max(1.0, std::abs(lo) * 0.05);
        lo -= pad; hi += pad;
    }
    const int n = static_cast<int>(values.size());
    auto X = [&](int i) {
        return left + static_cast<int>((right - left) *
            (n == 1 ? 0.0 : double(i) / (n - 1)));
    };
    auto Y = [&](double v) {
        return bottom - static_cast<int>((bottom - top) *
            ((v - lo) / (hi - lo)));
    };

    HPEN grid = CreatePen(PS_DOT, 1, RGB(190, 190, 190));
    HPEN axis = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN graph = CreatePen(PS_SOLID, 2, RGB(0, 102, 204));
    HGDIOBJ oldPen = SelectObject(dc, grid);
    for (int i = 0; i <= 4; ++i) {
        double v = lo + (hi - lo) * i / 4;
        int y = Y(v);
        MoveToEx(dc, left, y, nullptr);
        LineTo(dc, right, y);
        Print(dc, 5, y - 8, Format(v));
    }
    SelectObject(dc, axis);
    MoveToEx(dc, left, top, nullptr);
    LineTo(dc, left, bottom);
    LineTo(dc, right, bottom);
    Print(dc, 8, 8, L"Y - значення");
    Print(dc, left, bottom + 30, L"X - індекс");

    // Підписи індексів не накладаються для великих векторів.
    int step = std::max(1, (n - 1 + 7) / 8);
    for (int i = 0; i < n; i += step) {
        int x = X(i);
        MoveToEx(dc, x, bottom, nullptr);
        LineTo(dc, x, bottom + 5);
        Print(dc, x - 5, bottom + 8, std::to_wstring(i));
    }
    if ((n - 1) % step && right - X(((n - 1) / step) * step) > 24)
        Print(dc, right - 12, bottom + 8, std::to_wstring(n - 1));

    SelectObject(dc, graph);
    MoveToEx(dc, X(0), Y(values[0]), nullptr);
    for (int i = 1; i < n; ++i)
        LineTo(dc, X(i), Y(values[i]));
    if (n <= 30) {
        HBRUSH brush = CreateSolidBrush(RGB(0, 102, 204));
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        for (int i = 0; i < n; ++i)
            Ellipse(dc, X(i) - 3, Y(values[i]) - 3,
                X(i) + 4, Y(values[i]) + 4);
        SelectObject(dc, oldBrush);
        DeleteObject(brush);
    }
    SelectObject(dc, oldPen);
    DeleteObject(grid); DeleteObject(axis); DeleteObject(graph);
}

LRESULT CALLBACK WndProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_READ_VECTOR:
        if (wp < 1 || wp > 1000 || !GetVectorFromClipboard(wnd, wp)) {
            values.clear();
            InvalidateRect(wnd, nullptr, TRUE);
            return FALSE;
        }
        InvalidateRect(wnd, nullptr, TRUE);
        return TRUE;
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(wnd, &ps);
        RECT rect{};
        GetClientRect(wnd, &rect);
        DrawGraph(dc, rect);
        EndPaint(wnd, &ps);
        return 0;
    }
    case WM_SIZE:
        InvalidateRect(wnd, nullptr, TRUE);
        return 0;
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
    wc.lpszClassName = L"OBJECT3_CLASS";
    if (!RegisterClassExW(&wc)) return 1;
    HWND wnd = CreateWindowW(wc.lpszClassName, L"Object3 - Візуалізатор графіка",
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
