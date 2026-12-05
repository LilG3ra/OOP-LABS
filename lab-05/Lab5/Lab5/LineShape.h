#pragma once
#include "Shape.h"

class LineShape : virtual public Shape {
public:
    void Show(HDC hdc, bool outline = false) override;
    Shape* Clone() const override;
    const wchar_t* GetName() const override;
};
