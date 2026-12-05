#include "framework.h"
#include "Lab2.h"
#include "Resource.h"
#include "shape_editor.h"

#define MAX_LOADSTRING 100

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Створення об'єкта графічного редактора
ShapeObjectsEditor editor;

// Оголошення функцій
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);

// Головна функція програми
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Завантаження ресурсів програми
    LoadStringW(hInstance, IDS_APP_TITLE,
        szTitle, MAX_LOADSTRING);

    LoadStringW(hInstance, IDC_LAB2,
        szWindowClass, MAX_LOADSTRING);

    MyRegisterClass(hInstance);

    // Створення головного вікна
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(
        hInstance, MAKEINTRESOURCE(IDC_LAB2));

    MSG msg;

    // Цикл обробки повідомлень
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd,
            hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

// Реєстрація класу головного вікна
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;

    wcex.hIcon = LoadIcon(hInstance,
        MAKEINTRESOURCE(IDI_LAB2));

    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB2);
    wcex.lpszClassName = szWindowClass;

    wcex.hIconSm = LoadIcon(wcex.hInstance,
        MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

// Створення головного вікна програми
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(
        szWindowClass,
        L"Lab2",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hWnd)
    {
        return FALSE;
    }

    // Відображення вікна
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// Обробка повідомлень головного вікна
LRESULT CALLBACK WndProc(HWND hWnd, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        // Натискання лівої кнопки миші
    case WM_LBUTTONDOWN:
        editor.OnLButtonDown(hWnd);
        break;

        // Відпускання лівої кнопки миші
    case WM_LBUTTONUP:
        editor.OnLButtonUp(hWnd);
        break;

        // Переміщення курсора
    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd);
        break;

        // Перемальовування вікна
    case WM_PAINT:
        editor.OnPaint(hWnd);
        break;

        // Обробка пунктів меню
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);

        switch (wmId)
        {
            // Вибір режиму малювання крапки
        case IDM_POINT:
            editor.StartPointEditor(hWnd);
            break;

            // Вибір режиму малювання лінії
        case IDM_LINE:
            editor.StartLineEditor(hWnd);
            break;

            // Вибір режиму малювання прямокутника
        case IDM_RECT:
            editor.StartRectEditor(hWnd);
            break;

            // Вибір режиму малювання еліпса
        case IDM_ELLIPSE:
            editor.StartEllipseEditor(hWnd);
            break;

            // Відкриття вікна "Про програму"
        case IDM_ABOUT:
            DialogBox(hInst,
                MAKEINTRESOURCE(IDD_ABOUTBOX),
                hWnd, About);
            break;

            // Вихід із програми
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProc(hWnd,
                message, wParam, lParam);
        }
    }
    break;

    // Завершення роботи програми
    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd,
            message, wParam, lParam);
    }

    return 0;
}

// Обробка діалогового вікна "Про програму"
INT_PTR CALLBACK About(HWND hDlg, UINT message,
    WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        return TRUE;

    case WM_COMMAND:

        // Закриття діалогового вікна
        if (LOWORD(wParam) == IDOK ||
            LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return TRUE;
        }
        break;
    }

    return FALSE;
}
