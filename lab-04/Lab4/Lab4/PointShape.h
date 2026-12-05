#pragma once
#include "Shape.h"

class PointShape : virtual public Shape {
public:
    void Show(HDC hdc, bool outline = false) override;
    Shape* Clone() const override;
};
