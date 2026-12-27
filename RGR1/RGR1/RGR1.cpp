#include "framework.h"
#include "RGR1.h"
#include "MainWindow.h"

#define MAX_LOADSTRING 100

HINSTANCE hInst;

WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

MainWindow mainWindow;

ATOM MyRegisterClass(HINSTANCE hInstance);

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);

LRESULT CALLBACK WndProc(
    HWND hWnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
);

INT_PTR CALLBACK About(
    HWND hDlg,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
);

int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(
        hInstance,
        IDS_APP_TITLE,
        szTitle,
        MAX_LOADSTRING
    );

    LoadStringW(
        hInstance,
        IDC_RGR1,
        szWindowClass,
        MAX_LOADSTRING
    );

    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
        return FALSE;

    HACCEL hAccelTable = LoadAccelerators(
        hInstance,
        MAKEINTRESOURCE(IDC_RGR1)
    );

    MSG msg{};

    while (true)
    {
        BOOL result = GetMessage(
            &msg,
            nullptr,
            0,
            0
        );

        if (result <= 0)
        {
            if (result == -1)
                return -1;

            break;
        }

        if (!hAccelTable ||
            !TranslateAccelerator(
                msg.hwnd,
                hAccelTable,
                &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return static_cast<int>(msg.wParam);
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex{};

    wcex.cbSize = sizeof(WNDCLASSEXW);

    wcex.style = CS_HREDRAW | CS_VREDRAW;

    wcex.lpfnWndProc = WndProc;

    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;

    wcex.hInstance = hInstance;

    wcex.hIcon = LoadIcon(
        hInstance,
        MAKEINTRESOURCE(IDI_RGR1)
    );

    wcex.hCursor = LoadCursor(
        nullptr,
        IDC_ARROW
    );

    wcex.hbrBackground =
        reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    wcex.lpszMenuName =
        MAKEINTRESOURCEW(IDC_RGR1);

    wcex.lpszClassName = szWindowClass;

    wcex.hIconSm = LoadIcon(
        wcex.hInstance,
        MAKEINTRESOURCE(IDI_SMALL)
    );

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(
    HINSTANCE hInstance,
    int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        0,
        1200,
        850,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hWnd)
        return FALSE;

    ShowWindow(hWnd, nCmdShow);

    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(
    HWND hWnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        if (!mainWindow.initialize(hWnd))
            return -1;

        return 0;

    case WM_SIZE:
        mainWindow.resize(
            LOWORD(lParam),
            HIWORD(lParam)
        );

        return 0;

    case WM_COMMAND:
        if (mainWindow.handleCommand(wParam, lParam))
            return 0;

        switch (LOWORD(wParam))
        {
        case IDM_ABOUT:
            DialogBox(
                hInst,
                MAKEINTRESOURCE(IDD_ABOUTBOX),
                hWnd,
                About
            );
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProc(
                hWnd,
                message,
                wParam,
                lParam
            );
        }

        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps{};

        HDC hdc = BeginPaint(hWnd, &ps);

        mainWindow.draw(hdc);

        EndPaint(hWnd, &ps);

        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProc(
            hWnd,
            message,
            wParam,
            lParam
        );
    }
}

INT_PTR CALLBACK About(
    HWND hDlg,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        return static_cast<INT_PTR>(TRUE);

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK ||
            LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));

            return static_cast<INT_PTR>(TRUE);
        }

        break;
    }

    return static_cast<INT_PTR>(FALSE);
}