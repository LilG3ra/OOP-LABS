#pragma once
#include "Shape.h"
#include "my_table.h"
#include <array>
#include <memory>
#include <cstddef>

class MyEditor {
private:
    static constexpr std::size_t MAX_SHAPES = 108;
    std::array<std::unique_ptr<Shape>, MAX_SHAPES> shapes;
    std::size_t count = 0;
    std::unique_ptr<Shape> selected;
    std::unique_ptr<Shape> preview;
    MyTable table;
    long xstart = 0, ystart = 0;
    bool isDrawing = false;

    MyEditor() = default;
    ~MyEditor() = default;
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void Add(HWND hWnd, std::unique_ptr<Shape> shape);
    bool SaveShapeToFile(const Shape& shape) const;

public:
    static MyEditor& getInstance();
    MyTable& Table() { return table; }

    void Start(Shape* shape);
    void OnLButtonDown(HWND hWnd, long x, long y);
    void OnLButtonUp(HWND hWnd, long x, long y);
    void OnMouseMove(HWND hWnd, long x, long y);
    void OnPaint(HWND hWnd);
    void OnCancel(HWND hWnd);
};
