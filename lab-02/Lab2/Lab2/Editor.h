#pragma once
#include <windows.h>
#include "shape.h"

#define MAX_SHAPES 107

class Editor {
public:
    virtual ~Editor() {}
    virtual void OnLButtonDown(HWND hWnd) = 0;
    virtual void OnLButtonUp(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};

class ShapeEditor : public Editor {
protected:
    static Shape* pcshape[MAX_SHAPES];
    static int shapeCount;
    static long xstart, ystart, xend, yend;
    static bool isDrawing;

public:
    ShapeEditor();
    virtual ~ShapeEditor();
    static void ClearShapes(); //звільнюю пам'ять по при операторі new коли фігури створюються, то їх треба видаляти через delete

    void OnPaint(HWND hWnd) override;
    void OnLButtonDown(HWND hWnd) override;
    void OnLButtonUp(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
};

class PointEditor : public ShapeEditor {
public:
    void OnLButtonDown(HWND hWnd) override;
};

class LineEditor : public ShapeEditor {
public:
    void OnMouseMove(HWND hWnd) override;
    void OnLButtonUp(HWND hWnd) override;
};

class RectEditor : public ShapeEditor {
public:
    void OnLButtonDown(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnLButtonUp(HWND hWnd) override;
};

class EllipseEditor : public ShapeEditor {
public:
    void OnMouseMove(HWND hWnd) override;
    void OnLButtonUp(HWND hWnd) override;
};