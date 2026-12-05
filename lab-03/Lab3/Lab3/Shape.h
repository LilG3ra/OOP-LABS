#pragma once
#include <windows.h>

class Shape {
protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
public:
    virtual ~Shape() = default;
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
        HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(BLACK_PEN));
        MoveToEx(hdc, xs1, ys1, NULL);
        LineTo(hdc, xs2, ys2);
        SelectObject(hdc, oldPen);
    }
};

class RectShape : public Shape {
public:
    void Show(HDC hdc) override {
        HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(BLACK_PEN));
        HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, xs1, ys1, xs2, ys2);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
    }
};

class EllipseShape : public Shape {
public:
    void Show(HDC hdc) override {
        HBRUSH brush = CreateSolidBrush(RGB(144, 238, 144));
        HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(BLACK_PEN));
        HGDIOBJ oldBrush = SelectObject(hdc, brush);
        Ellipse(hdc, xs1, ys1, xs2, ys2);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(brush);
    }
};
