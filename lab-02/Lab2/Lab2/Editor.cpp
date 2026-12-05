#include "framework.h"
#include "editor.h"

// Масив для збереження графічних об'єктів
Shape* ShapeEditor::pcshape[MAX_SHAPES] = { nullptr };
int ShapeEditor::shapeCount = 0;

// Початкові та кінцеві координати
long ShapeEditor::xstart = 0;
long ShapeEditor::ystart = 0;
long ShapeEditor::xend = 0;
long ShapeEditor::yend = 0;

// Стан малювання
bool ShapeEditor::isDrawing = false;

ShapeEditor::ShapeEditor() {}
ShapeEditor::~ShapeEditor() {}

// Звільнення пам'яті створених фігур
void ShapeEditor::ClearShapes() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }

    shapeCount = 0;
}

// Відображення всіх створених фігур
void ShapeEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) pcshape[i]->Show(hdc);
    }

    EndPaint(hWnd, &ps);
}

// Натискання лівої кнопки миші
void ShapeEditor::OnLButtonDown(HWND hWnd) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    // Зберігаємо початкові координати
    xstart = xend = pt.x;
    ystart = yend = pt.y;
    isDrawing = true;
}

// Завершення малювання фігури
void ShapeEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    // Зберігаємо кінцеві координати
    xend = pt.x;
    yend = pt.y;

    isDrawing = false;
    InvalidateRect(hWnd, NULL, TRUE);
}

// Малювання гумового сліду
void ShapeEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    // Створюємо чорне пунктирне перо
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    // Стираємо попередній контур
    Rectangle(hdc, xstart, ystart, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    // Оновлюємо координати курсора
    xend = pt.x;
    yend = pt.y;

    // Малюємо новий контур
    Rectangle(hdc, xstart, ystart, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

// Створення крапки
void PointEditor::OnLButtonDown(HWND hWnd) {
    ShapeEditor::OnLButtonDown(hWnd);

    // булеве значення 0, бо для крапки гумовий слід не треба
    isDrawing = false;

    if (shapeCount < MAX_SHAPES) {
        PointShape* p = new PointShape();
        p->Set(xstart, ystart, xstart, ystart);

        // Додаємо крапку до масиву
        pcshape[shapeCount++] = p;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

// Малювання гумового сліду лінії
void LineEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    // Стираємо попередню лінію
    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    xend = pt.x;
    yend = pt.y;

    // Малюємо нову лінію
    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

// Створення лінії після відпускання кнопки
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

// Збереження координат центру прямокутника
void RectEditor::OnLButtonDown(HWND hWnd) {
    ShapeEditor::OnLButtonDown(hWnd);
}

// Малювання гумового сліду прямокутника від центру
void RectEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    // Використовуємо контур без заповнення
    HBRUSH hOldBrush = (HBRUSH)SelectObject(
        hdc, GetStockObject(NULL_BRUSH));

    long dx = abs(xend - xstart);
    long dy = abs(yend - ystart);

    // Стираємо попередній прямокутник
    Rectangle(hdc, xstart - dx, ystart - dy,
        xstart + dx, ystart + dy);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    xend = pt.x;
    yend = pt.y;

    // Розраховуємо відстань від центру до кута
    dx = abs(xend - xstart);
    dy = abs(yend - ystart);

    // Малюємо новий прямокутник від центру
    Rectangle(hdc, xstart - dx, ystart - dy,
        xstart + dx, ystart + dy);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

// Створення прямокутника
void RectEditor::OnLButtonUp(HWND hWnd) {
    if (!isDrawing) return;

    ShapeEditor::OnLButtonUp(hWnd);

    if (shapeCount < MAX_SHAPES) {
        RectShape* rect = new RectShape();

        long dx = abs(xend - xstart);
        long dy = abs(yend - ystart);

        // Визначаємо координати кутів відносно центру
        rect->Set(xstart - dx, ystart - dy,
            xstart + dx, ystart + dy);

        pcshape[shapeCount++] = rect;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

// Малювання гумового сліду для еліпса
void EllipseEditor::OnMouseMove(HWND hWnd) {
    ShapeEditor::OnMouseMove(hWnd);
}

// Створення еліпса за двома протилежними кутами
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
