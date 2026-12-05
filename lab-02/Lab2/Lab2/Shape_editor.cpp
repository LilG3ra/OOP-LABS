#include "framework.h"
#include "shape_editor.h"

// Конструктор редактора
ShapeObjectsEditor::ShapeObjectsEditor() {
    pse = nullptr;
}

// Звільнення пам'яті при завершенні програми
ShapeObjectsEditor::~ShapeObjectsEditor() {
    if (pse) delete pse;

    ShapeEditor::ClearShapes();
}

// Вибір режиму малювання крапки
void ShapeObjectsEditor::StartPointEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new PointEditor();
    SetWindowTextW(hWnd, L"Режим: Крапка");
}

// Вибір режиму малювання лінії
void ShapeObjectsEditor::StartLineEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new LineEditor();
    SetWindowTextW(hWnd, L"Режим: Лінія");
}

// Вибір режиму малювання прямокутника
void ShapeObjectsEditor::StartRectEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new RectEditor();
    SetWindowTextW(hWnd, L"Режим: Прямокутник");
}

// Вибір режиму малювання еліпса
void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new EllipseEditor();
    SetWindowTextW(hWnd, L"Режим: Еліпс");
}

// Натискання лівої кнопки миші
void ShapeObjectsEditor::OnLButtonDown(HWND hWnd) {
    if (pse) pse->OnLButtonDown(hWnd);
}

// Відпускання лівої кнопки миші
void ShapeObjectsEditor::OnLButtonUp(HWND hWnd) {
    if (pse) pse->OnLButtonUp(hWnd);
}

// Переміщення курсора
void ShapeObjectsEditor::OnMouseMove(HWND hWnd) {
    if (pse) pse->OnMouseMove(hWnd);
}

// Перемальовування вікна програми
void ShapeObjectsEditor::OnPaint(HWND hWnd) {
    if (pse) {
        pse->OnPaint(hWnd);
    }
    else {
        // Якщо режим малювання ще не вибрано
        PAINTSTRUCT ps;
        BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
    }
}
