#pragma once
#include <windows.h>
#include "editor.h"

class ShapeObjectsEditor {
private:
    Editor* pse;
public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();

    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);
    void StartLineOOEditor(HWND hWnd);
    void StartCubeEditor(HWND hWnd);

    void OnLButtonDown(HWND hWnd);
    void OnLButtonUp(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};