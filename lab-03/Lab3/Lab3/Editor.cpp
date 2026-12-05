#include "framework.h"
#include "Editor.h"

Shape* ShapeEditor::pcshape[MAX_SHAPES] = {};
int ShapeEditor::shapeCount = 0;

void ShapeEditor::ClearShapes() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }
    shapeCount = 0;
}

void ShapeEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < shapeCount; ++i) {
        pcshape[i]->Show(hdc);
    }

    if (isDrawing) {
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        DrawPreview(hdc);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    EndPaint(hWnd, &ps);
}

void ShapeEditor::UpdateEndPoint(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;
}

void ShapeEditor::OnLButtonDown(HWND hWnd) {
    if (shapeCount >= MAX_SHAPES) return;
    UpdateEndPoint(hWnd);
    xstart = xend;
    ystart = yend;
    isDrawing = true;
    SetCapture(hWnd);
}

void ShapeEditor::OnLButtonUp(HWND hWnd) {
    isDrawing = false;
    if (GetCapture() == hWnd) ReleaseCapture();
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShapeEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;
    UpdateEndPoint(hWnd);
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShapeEditor::OnCaptureChanged(HWND hWnd) {
    isDrawing = false;
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShapeEditor::FinishDrawing(HWND hWnd, Shape* shape) {
    if (shape && shapeCount < MAX_SHAPES)
        pcshape[shapeCount++] = shape;
    else
        delete shape;
    ShapeEditor::OnLButtonUp(hWnd);
}

void PointEditor::DrawPreview(HDC) {}

void PointEditor::OnLButtonDown(HWND hWnd) {
    if (shapeCount >= MAX_SHAPES) return;
    UpdateEndPoint(hWnd);
    PointShape* point = new PointShape();
    point->Set(xend, yend, xend, yend);
    FinishDrawing(hWnd, point);
}

void LineEditor::DrawPreview(HDC hdc) {
    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);
}

void LineEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    UpdateEndPoint(hWnd);
    LineShape* line = new LineShape();
    line->Set(xstart, ystart, xend, yend);
    FinishDrawing(hWnd, line);
}

void RectEditor::DrawPreview(HDC hdc) {
    Rectangle(hdc, min(xstart, xend), min(ystart, yend),
        max(xstart, xend), max(ystart, yend));
}

void RectEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    UpdateEndPoint(hWnd);
    RectShape* rect = new RectShape();
    rect->Set(min(xstart, xend), min(ystart, yend),
        max(xstart, xend), max(ystart, yend));
    FinishDrawing(hWnd, rect);
}

void EllipseEditor::DrawPreview(HDC hdc) {
    long dx = labs(xend - xstart);
    long dy = labs(yend - ystart);
    Ellipse(hdc, xstart - dx, ystart - dy,
        xstart + dx, ystart + dy);
}

void EllipseEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;
    UpdateEndPoint(hWnd);
    long dx = labs(xend - xstart);
    long dy = labs(yend - ystart);
    EllipseShape* ellipse = new EllipseShape();
    ellipse->Set(xstart - dx, ystart - dy,
        xstart + dx, ystart + dy);
    FinishDrawing(hWnd, ellipse);
}
