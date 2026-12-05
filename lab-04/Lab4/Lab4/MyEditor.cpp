#include "MyEditor.h"

MyEditor::~MyEditor() {
    for (std::size_t i = 0; i < count; ++i)
        delete pshape[i];
    delete[] pshape;
}

void MyEditor::Start(Shape* shape) {
    selected.reset(shape);
}

void MyEditor::Add(std::unique_ptr<Shape>& shape) {
    if (count == capacity) {
        const std::size_t next = capacity ? capacity * 2 : 16;
        Shape** arr = new Shape*[next];
        for (std::size_t i = 0; i < count; ++i)
            arr[i] = pshape[i];
        delete[] pshape;
        pshape = arr;
        capacity = next;
    }
    pshape[count++] = shape.release();
}

void MyEditor::OnLButtonDown(HWND hWnd, long x, long y) {
    if (!selected || isDrawing) return;
    xstart = x; ystart = y;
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
    Add(preview);
    isDrawing = false;
    if (GetCapture() == hWnd) ReleaseCapture();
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
        pshape[i]->Show(hdc);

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
