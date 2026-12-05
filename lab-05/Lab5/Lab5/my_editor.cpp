#include "framework.h"
#include "my_editor.h"
#include "my_table.h"
#include <stdio.h>

MyEditor::MyEditor() : shapeCount(0), pse(nullptr) {
    for (int i = 0; i < MAX_SHAPES; ++i) pcshape[i] = nullptr;
}

MyEditor::~MyEditor() {
    if (pse) delete pse;
    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) delete pcshape[i];
    }
}

void MyEditor::StartPointEditor(HWND hWnd) {
    if (pse) delete pse; pse = new PointEditor();
    SetWindowTextW(hWnd, L"Lab5 - Mode: Point");
}
void MyEditor::StartLineEditor(HWND hWnd) {
    if (pse) delete pse; pse = new LineEditor();
    SetWindowTextW(hWnd, L"Lab5 - Mode: Line");
}
void MyEditor::StartRectEditor(HWND hWnd) {
    if (pse) delete pse; pse = new RectEditor();
    SetWindowTextW(hWnd, L"Lab5 - Mode: Rectangle");
}
void MyEditor::StartEllipseEditor(HWND hWnd) {
    if (pse) delete pse; pse = new EllipseEditor();
    SetWindowTextW(hWnd, L"Lab5 - Mode: Ellipse");
}
void MyEditor::StartLineOOEditor(HWND hWnd) {
    if (pse) delete pse; pse = new LineOOEditor();
    SetWindowTextW(hWnd, L"Lab5 - Mode: LineOO");
}
void MyEditor::StartCubeEditor(HWND hWnd) {
    if (pse) delete pse; pse = new CubeEditor();
    SetWindowTextW(hWnd, L"Lab5 - Mode: Cube");
}

void MyEditor::OnLButtonDown(HWND hWnd) { if (pse) pse->OnLButtonDown(hWnd); }
void MyEditor::OnLButtonUp(HWND hWnd) { if (pse) pse->OnLButtonUp(hWnd); }
void MyEditor::OnMouseMove(HWND hWnd) { if (pse) pse->OnMouseMove(hWnd); }

void MyEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) pcshape[i]->Show(hdc);
    }
    EndPaint(hWnd, &ps);
}

void MyEditor::AddShape(HWND hWnd, Shape* pShape) {
    if (shapeCount < MAX_SHAPES && pShape) {
        pcshape[shapeCount++] = pShape;
        g_TableWindow.AddRow(pShape->GetName().c_str(), pShape->GetX1(), pShape->GetY1(), pShape->GetX2(), pShape->GetY2());
        SaveShapeToFile(pShape);
        InvalidateRect(hWnd, NULL, TRUE);
    }
    else {
        delete pShape;
    }
}

void MyEditor::SaveShapeToFile(Shape* pShape) {
    FILE* fout = nullptr;
    if (fopen_s(&fout, "objects.txt", "a, ccs=UTF-8") == 0 && fout) {
        fwprintf(fout, L"%s\t%ld\t%ld\t%ld\t%ld\n",
            pShape->GetName().c_str(),
            pShape->GetX1(), pShape->GetY1(),
            pShape->GetX2(), pShape->GetY2());
        fclose(fout);
    }
}