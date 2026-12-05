#pragma once
#include <windows.h>
#include "Shape.h"

#define MAX_SHAPES 108

class Editor {
public:
    virtual ~Editor() = default;
    virtual void OnLButtonDown(HWND hWnd) = 0;
    virtual void OnLButtonUp(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
    virtual void OnCaptureChanged(HWND hWnd) = 0;
};

class ShapeEditor : public Editor {
protected:
    static Shape* pcshape[MAX_SHAPES];
    static int shapeCount;
    long xstart = 0, ystart = 0, xend = 0, yend = 0;
    bool isDrawing = false;

    void UpdateEndPoint(HWND hWnd);
    void FinishDrawing(HWND hWnd, Shape* shape);
    virtual void DrawPreview(HDC hdc) = 0;
public:
    ~ShapeEditor() override = default;
    static void ClearShapes();
    void OnPaint(HWND hWnd) override;
    void OnLButtonDown(HWND hWnd) override;
    void OnLButtonUp(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnCaptureChanged(HWND hWnd) override;
};

class PointEditor : public ShapeEditor {
protected:
    void DrawPreview(HDC hdc) override;
public:
    void OnLButtonDown(HWND hWnd) override;
};

class LineEditor : public ShapeEditor {
protected:
    void DrawPreview(HDC hdc) override;
public:
    void OnLButtonUp(HWND hWnd) override;
};

class RectEditor : public ShapeEditor {
protected:
    void DrawPreview(HDC hdc) override;
public:
    void OnLButtonUp(HWND hWnd) override;
};

class EllipseEditor : public ShapeEditor {
protected:
    void DrawPreview(HDC hdc) override;
public:
    void OnLButtonUp(HWND hWnd) override;
};
