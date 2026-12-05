#include "framework.h"
#include "module1_resource.h"
#include "module1.h"

static wchar_t* g_pBuffer = nullptr;
static int g_maxCount = 0;

// Обробка подій вікна вибору групи
static INT_PTR CALLBACK DlgProc_MOD1(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        // Заповнюємо список назвами груп
    case WM_INITDIALOG: {
        const wchar_t* groups[] = { L"IM-51", L"IM-55", L"IM-52", L"IM-54" };
        for (int i = 0; i < 4; ++i) {
            SendDlgItemMessageW(hDlg, IDC_LIST_GROUPS, LB_ADDSTRING, 0, (LPARAM)groups[i]);
        }
        return (INT_PTR)TRUE;
    }
                      // Закриття вікна через хрестик
    case WM_CLOSE:
        EndDialog(hDlg, 0);
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            // Отримуємо номер вибраного рядка
            LRESULT indx = SendDlgItemMessageW(hDlg, IDC_LIST_GROUPS, LB_GETCURSEL, 0, 0);
            if (indx != LB_ERR && g_pBuffer != nullptr && g_maxCount > 0) {
                // Перевіряємо довжину тексту
                LRESULT length = SendDlgItemMessageW(
                    hDlg, IDC_LIST_GROUPS, LB_GETTEXTLEN, indx, 0);
                if (length == LB_ERR || length >= g_maxCount) {
                    return (INT_PTR)TRUE;
                }
                // Записуємо назву вибраної групи в буфер
                SendDlgItemMessageW(hDlg, IDC_LIST_GROUPS, LB_GETTEXT, indx, (LPARAM)g_pBuffer);
                EndDialog(hDlg, IDOK);
            }
            else {
                MessageBoxW(hDlg, L"Будь ласка, оберіть групу зі списку!", L"Увага", MB_OK | MB_ICONWARNING);
            }
            return (INT_PTR)TRUE;
        }
        // Обробка кнопки скасування
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, 0);
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

// Відкриваємо перше діалогове вікно
int Func_MOD1(HWND hWnd, wchar_t* outBuffer, int maxCount) {
    g_pBuffer = outBuffer;
    g_maxCount = maxCount;
    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    return (int)DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_DIALOG_MOD1), hWnd, DlgProc_MOD1);
}
