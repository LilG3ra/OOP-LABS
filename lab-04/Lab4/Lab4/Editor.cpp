#include "framework.h"
#include "editor.h"

Shape* ShapeEditor::pcshape[MAX_SHAPES] = { nullptr };
int ShapeEditor::shapeCount = 0;
long ShapeEditor::xstart = 0;
long ShapeEditor::ystart = 0;
long ShapeEditor::xend = 0;
long ShapeEditor::yend = 0;
bool ShapeEditor::isDrawing = false;

ShapeEditor::ShapeEditor() {}
ShapeEditor::~ShapeEditor() {}

void ShapeEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) pcshape[i]->Show(hdc);
    }
    EndPaint(hWnd, &ps);
}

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
    if (shapeCount < MAX_SHAPES) {
        PointShape* p = new PointShape();
        p->Set(xstart, ystart, xstart, ystart);
        pcshape[shapeCount++] = p;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void LineEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void LineEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    if (shapeCount < MAX_SHAPES) {
        LineShape* line = new LineShape();
        line->Set(xstart, ystart, xend, yend);
        pcshape[shapeCount++] = line;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void RectEditor::OnLButtonDown(HWND hWnd) {
    ShapeEditor::OnLButtonDown(hWnd);
}

void RectEditor::OnMouseMove(HWND hWnd) {
    ShapeEditor::OnMouseMove(hWnd);
}

void RectEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    if (shapeCount < MAX_SHAPES) {
        RectShape* rect = new RectShape();
        long dx = abs(xend - xstart);
        long dy = abs(yend - ystart);
        rect->Set(xstart - dx, ystart - dy, xstart + dx, ystart + dy);
        pcshape[shapeCount++] = rect;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void EllipseEditor::OnMouseMove(HWND hWnd) {
    ShapeEditor::OnMouseMove(hWnd);
}

void EllipseEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    if (shapeCount < MAX_SHAPES) {
        EllipseShape* el = new EllipseShape();
        el->Set(xstart, ystart, xend, yend);
        pcshape[shapeCount++] = el;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void LineOOEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void LineOOEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    if (shapeCount < MAX_SHAPES) {
        LineOOShape* lineOO = new LineOOShape();
        lineOO->Set(xstart, ystart, xend, yend);
        pcshape[shapeCount++] = lineOO;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

void CubeEditor::OnMouseMove(HWND hWnd) {
    ShapeEditor::OnMouseMove(hWnd);
}

void CubeEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    ShapeEditor::OnLButtonUp(hWnd);
    if (shapeCount < MAX_SHAPES) {
        CubeShape* cb = new CubeShape();
        cb->Set(xstart, ystart, xend, yend);
        pcshape[shapeCount++] = cb;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}