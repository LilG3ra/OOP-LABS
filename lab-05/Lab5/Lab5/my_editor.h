#pragma once
#include <windows.h>
#include "editor.h"
#include "shape.h"

#define MAX_SHAPES 107

class MyEditor {
private:
    Shape* pcshape[MAX_SHAPES];
    int shapeCount;
    Editor* pse;

    MyEditor();
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

public:
    // Singleton Мейєрса
    static MyEditor& getInstance() {
        static MyEditor instance;
        return instance;
    }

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

    void AddShape(HWND hWnd, Shape* pShape);
    void SaveShapeToFile(Shape* pShape);
};