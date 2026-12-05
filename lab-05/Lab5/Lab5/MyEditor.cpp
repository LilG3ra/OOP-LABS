#include "MyEditor.h"
#include <cstdio>
#include <cwchar>
#include <utility>

MyEditor& MyEditor::getInstance() {
    static MyEditor instance;
    return instance;
}

void MyEditor::Start(Shape* shape) {
    selected.reset(shape);
}

bool MyEditor::SaveShapeToFile(const Shape& shape) const {
    FILE* file = nullptr;
    if (_wfopen_s(&file, L"objects.txt", L"a, ccs=UTF-8") != 0 || !file)
        return false;
    const int result = fwprintf(file, L"%ls\t%ld\t%ld\t%ld\t%ld\n",
        shape.GetName(), shape.GetX1(), shape.GetY1(),
        shape.GetX2(), shape.GetY2());
    const int closed = fclose(file);
    return result >= 0 && closed == 0;
}

void MyEditor::Add(HWND hWnd, std::unique_ptr<Shape> shape) {
    if (!shape) return;
    if (count == MAX_SHAPES) {
        MessageBoxW(hWnd, L"Досягнуто межі 108 об’єктів.",
            L"Lab5", MB_OK | MB_ICONINFORMATION);
        return;
    }
    const Shape& s = *shape;
    table.Add(s.GetName(), s.GetX1(), s.GetY1(), s.GetX2(), s.GetY2());
    shapes[count++] = std::move(shape);
    if (!SaveShapeToFile(s))
        MessageBoxW(hWnd, L"Не вдалося записати objects.txt.",
            L"Lab5", MB_OK | MB_ICONWARNING);
}

void MyEditor::OnLButtonDown(HWND hWnd, long x, long y) {
    if (!selected || isDrawing) return;
    xstart = x;
    ystart = y;
    preview.reset(selected->Clone());
    preview->SetDrag(x, y, x, y);
    isDrawing = true;
    SetCapture(hWnd);
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnMouseMove(HWND hWnd, long x, long y) {
    if (!isDrawing) return;
    preview->SetDrag(xstart, ystart, x, y);
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnLButtonUp(HWND hWnd, long x, long y) {
    if (!isDrawing) return;
    preview->SetDrag(xstart, ystart, x, y);
    isDrawing = false;
    if (GetCapture() == hWnd) ReleaseCapture();
    Add(hWnd, std::move(preview));
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnCancel(HWND hWnd) {
    if (!isDrawing) return;
    isDrawing = false;
    preview.reset();
    if (GetCapture() == hWnd) ReleaseCapture();
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(BLACK_PEN));

    for (std::size_t i = 0; i < count; ++i)
        shapes[i]->Show(hdc);

    if (isDrawing && preview) {
        HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
        if (pen) {
            HGDIOBJ old = SelectObject(hdc, pen);
            preview->Show(hdc, true);
            SelectObject(hdc, old);
            DeleteObject(pen);
        }
    }
    SelectObject(hdc, oldPen);
    EndPaint(hWnd, &ps);
}
