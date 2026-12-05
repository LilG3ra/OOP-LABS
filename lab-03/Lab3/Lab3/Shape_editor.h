#pragma once
#include <windows.h>
#include "Editor.h"
#include "Toolbar.h"

class ShapeObjectsEditor {
private:
    Editor* pse;
    UINT activeMode;
    void SelectEditor(HWND hWnd, Editor* next, UINT mode);
public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();

    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);

    void OnLButtonDown(HWND hWnd);
    void OnLButtonUp(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
    void OnCaptureChanged(HWND hWnd);
    void OnInitMenuPopup(HMENU menu);
    bool OnCommand(HWND hWnd, UINT id, ToolbarManager& toolbar);
    void OnDestroy();
};
