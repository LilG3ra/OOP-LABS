#include "framework.h"
#include "Shape_editor.h"

ShapeObjectsEditor::ShapeObjectsEditor()
    : pse(new PointEditor()), activeMode(IDM_POINT) {}

ShapeObjectsEditor::~ShapeObjectsEditor() {
    delete pse;
    ShapeEditor::ClearShapes();
}

void ShapeObjectsEditor::SelectEditor(HWND hWnd, Editor* next, UINT mode) {
    if (GetCapture() == hWnd) ReleaseCapture();
    delete pse;
    pse = next;
    activeMode = mode;
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd) {
    SelectEditor(hWnd, new PointEditor(), IDM_POINT);
}

void ShapeObjectsEditor::StartLineEditor(HWND hWnd) {
    SelectEditor(hWnd, new LineEditor(), IDM_LINE);
}

void ShapeObjectsEditor::StartRectEditor(HWND hWnd) {
    SelectEditor(hWnd, new RectEditor(), IDM_RECT);
}

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd) {
    SelectEditor(hWnd, new EllipseEditor(), IDM_ELLIPSE);
}

void ShapeObjectsEditor::OnLButtonDown(HWND hWnd) {
    pse->OnLButtonDown(hWnd);
}

void ShapeObjectsEditor::OnLButtonUp(HWND hWnd) {
    pse->OnLButtonUp(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd) {
    pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnPaint(HWND hWnd) {
    pse->OnPaint(hWnd);
}

void ShapeObjectsEditor::OnCaptureChanged(HWND hWnd) {
    pse->OnCaptureChanged(hWnd);
}

void ShapeObjectsEditor::OnInitMenuPopup(HMENU menu) {
    if (GetMenuState(menu, IDM_POINT, MF_BYCOMMAND) != (UINT)-1) {
        CheckMenuRadioItem(menu, IDM_POINT, IDM_ELLIPSE,
            activeMode, MF_BYCOMMAND);
    }
}

bool ShapeObjectsEditor::OnCommand(HWND hWnd, UINT id,
    ToolbarManager& toolbar) {
    switch (id) {
    case IDM_POINT:
        StartPointEditor(hWnd);
        break;
    case IDM_LINE:
        StartLineEditor(hWnd);
        break;
    case IDM_RECT:
        StartRectEditor(hWnd);
        break;
    case IDM_ELLIPSE:
        StartEllipseEditor(hWnd);
        break;
    case IDM_EXIT:
        DestroyWindow(hWnd);
        return true;
    case IDM_ABOUT:
        MessageBoxW(hWnd, L"Lab3. Графічний редактор фігур.",
            L"Про програму", MB_OK | MB_ICONINFORMATION);
        return true;
    default:
        return false;
    }
    toolbar.PressButton(activeMode);
    return true;
}

void ShapeObjectsEditor::OnDestroy() {
    ShapeEditor::ClearShapes();
    PostQuitMessage(0);
}
