#pragma once
#include <windows.h>
#include <string>
#include <vector>

class MyTable {
private:
    struct Row {
        std::wstring name;
        long x1, y1, x2, y2;
    };
    std::vector<Row> rows;
    HWND hDlg = nullptr;

    static INT_PTR CALLBACK DialogProc(HWND, UINT, WPARAM, LPARAM);
    void InitList();
    void InsertRow(const Row& row, int index);

public:
    MyTable() = default;
    ~MyTable();
    MyTable(const MyTable&) = delete;
    MyTable& operator=(const MyTable&) = delete;

    void Show(HINSTANCE hInst, HWND parent);
    void Hide();
    void Toggle(HINSTANCE hInst, HWND parent);
    void Add(const wchar_t* name, long x1, long y1, long x2, long y2);
    HWND GetWindow() const { return hDlg; }
    bool IsWindowOpen() const { return hDlg != nullptr; }
};
