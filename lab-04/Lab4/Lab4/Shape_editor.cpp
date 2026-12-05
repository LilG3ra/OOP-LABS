#include "framework.h"
#include "shape_editor.h"

ShapeObjectsEditor::ShapeObjectsEditor() {
    pse = nullptr;
}

ShapeObjectsEditor::~ShapeObjectsEditor() {
    if (pse) delete pse;
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new PointEditor();
    SetWindowTextW(hWnd, L"Lab4 - Mode: Point");
}

void ShapeObjectsEditor::StartLineEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new LineEditor();
    SetWindowTextW(hWnd, L"Lab4 - Mode: Line");
}

void ShapeObjectsEditor::StartRectEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new RectEditor();
    SetWindowTextW(hWnd, L"Lab4 - Mode: Rectangle");
}

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new EllipseEditor();
    SetWindowTextW(hWnd, L"Lab4 - Mode: Ellipse");
}

void ShapeObjectsEditor::StartLineOOEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new LineOOEditor();
    SetWindowTextW(hWnd, L"Lab4 - Mode: LineOO");
}

void ShapeObjectsEditor::StartCubeEditor(HWND hWnd) {
    if (pse) delete pse;
    pse = new CubeEditor();
    SetWindowTextW(hWnd, L"Lab4 - Mode: Cube");
}

void ShapeObjectsEditor::OnLButtonDown(HWND hWnd) {
    if (pse) pse->OnLButtonDown(hWnd);
}

void ShapeObjectsEditor::OnLButtonUp(HWND hWnd) {
    if (pse) pse->OnLButtonUp(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd) {
    if (pse) pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnPaint(HWND hWnd) {
    if (pse) pse->OnPaint(hWnd);
}