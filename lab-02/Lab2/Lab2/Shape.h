#pragma once
#include <windows.h>

class Shape {
protected:
    // Початкові координати фігури
    long xs1 = 0, ys1 = 0;
    long xs2 = 0, ys2 = 0;
public:
    virtual ~Shape() {}
    void Set(long x1, long y1, long x2, long y2) {
        xs1 = x1; ys1 = y1; xs2 = x2; ys2 = y2;
    }
    virtual void Show(HDC hdc) = 0;
};

class PointShape : public Shape {
public:
    void Show(HDC hdc) override {
        SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
    }
};

class LineShape : public Shape {
public:
    void Show(HDC hdc) override {
        MoveToEx(hdc, xs1, ys1, NULL);
        LineTo(hdc, xs2, ys2);
    }
};

class RectShape : public Shape {
public:
    void Show(HDC hdc) override {

        HBRUSH hBrush = CreateSolidBrush(RGB(0, 255, 0));
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        Rectangle(hdc, xs1, ys1, xs2, ys2);

        SelectObject(hdc, hOldBrush);
        DeleteObject(hBrush);
    }
};

class EllipseShape : public Shape {
public:
    void Show(HDC hdc) override {

        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

        Ellipse(hdc, xs1, ys1, xs2, ys2);

        SelectObject(hdc, hOldBrush);
    }
};