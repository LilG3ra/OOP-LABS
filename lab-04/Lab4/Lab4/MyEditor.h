#pragma once
#include "Shape.h"
#include <memory>
#include <cstddef>

class MyEditor {
private:
    Shape** pshape = nullptr;
    std::size_t count = 0, capacity = 0;
    std::unique_ptr<Shape> selected;
    std::unique_ptr<Shape> preview;
    long xstart = 0, ystart = 0;
    bool isDrawing = false;

    void Add(std::unique_ptr<Shape>& shape);

public:
    MyEditor() = default;
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void Start(Shape* shape);
    void OnLButtonDown(HWND hWnd, long x, long y);
    void OnLButtonUp(HWND hWnd, long x, long y);
    void OnMouseMove(HWND hWnd, long x, long y);
    void OnPaint(HWND hWnd);
    void OnCancel(HWND hWnd);
};
