#include "framework.h"
#include "editor.h"
#include "my_editor.h"

long ShapeEditor::xstart = 0;
long ShapeEditor::ystart = 0;
long ShapeEditor::xend = 0;
long ShapeEditor::yend = 0;
bool ShapeEditor::isDrawing = false;

ShapeEditor::ShapeEditor() {}
ShapeEditor::~ShapeEditor() {}

void ShapeEditor::OnLButtonDown(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xstart = xend = pt.x;
    ystart = yend = pt.y;
    isDrawing = true;
}

void ShapeEditor::OnLButtonUp(HWND hWnd) {
    isDrawing = false;
}

void ShapeEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    Rectangle(hdc, xstart, ystart, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    Rectangle(hdc, xstart, ystart, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void PointEditor::OnLButtonDown(HWND hWnd) {
    ShapeEditor::OnLButtonDown(hWnd);
    PointShape* p = new PointShape();
    p->Set(xstart, ystart, xstart, ystart);
    MyEditor::getInstance().AddShape(hWnd, p);
}

void LineEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xstart, ystart, NULL); LineTo(hdc, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x; yend = pt.y;

    MoveToEx(hdc, xstart, ystart, NULL); LineTo(hdc, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void LineEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    LineShape* line = new LineShape();
    line->Set(xstart, ystart, xend, yend);
    MyEditor::getInstance().AddShape(hWnd, line);
}

void RectEditor::OnLButtonDown(HWND hWnd) { ShapeEditor::OnLButtonDown(hWnd); }
void RectEditor::OnMouseMove(HWND hWnd) { ShapeEditor::OnMouseMove(hWnd); }

void RectEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    RectShape* rect = new RectShape();
    long dx = abs(xend - xstart);
    long dy = abs(yend - ystart);
    rect->Set(xstart - dx, ystart - dy, xstart + dx, ystart + dy);
    MyEditor::getInstance().AddShape(hWnd, rect);
}

void EllipseEditor::OnMouseMove(HWND hWnd) { ShapeEditor::OnMouseMove(hWnd); }

void EllipseEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    EllipseShape* el = new EllipseShape();
    el->Set(xstart, ystart, xend, yend);
    MyEditor::getInstance().AddShape(hWnd, el);
}

void LineOOEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xstart, ystart, NULL); LineTo(hdc, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x; yend = pt.y;

    MoveToEx(hdc, xstart, ystart, NULL); LineTo(hdc, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void LineOOEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    LineOOShape* lineOO = new LineOOShape();
    lineOO->Set(xstart, ystart, xend, yend);
    MyEditor::getInstance().AddShape(hWnd, lineOO);
}

void CubeEditor::OnMouseMove(HWND hWnd) { ShapeEditor::OnMouseMove(hWnd); }

void CubeEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    CubeShape* cb = new CubeShape();
    cb->Set(xstart, ystart, xend, yend);
    MyEditor::getInstance().AddShape(hWnd, cb);
}