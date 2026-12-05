#include "framework.h"
#include "module2_resource.h"
#include "module2.h"

static wchar_t* g_pBuffer = nullptr;
static int g_maxCount = 0;

// Обробка подій вікна введення тексту
static INT_PTR CALLBACK DlgProc_MOD2(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

        // Закриття вікна без збереження тексту
    case WM_CLOSE:
        EndDialog(hDlg, 0);
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        // Обробка натискання кнопки OK
        if (LOWORD(wParam) == IDOK) {
            if (g_pBuffer != nullptr) {
                // Зчитуємо введений користувачем текст
                GetDlgItemText(hDlg, IDC_EDIT_TEXT, g_pBuffer, g_maxCount);
            }
            EndDialog(hDlg, IDOK);
            return (INT_PTR)TRUE;
        }
        // Скасовуємо введення тексту
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, 0);
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

// Відкриваємо друге діалогове вікно
int Func_MOD2(HWND hWnd, wchar_t* outBuffer, int maxCount) {
    g_pBuffer = outBuffer;
    g_maxCount = maxCount;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    return (int)DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG_MOD2), hWnd, DlgProc_MOD2);
}
