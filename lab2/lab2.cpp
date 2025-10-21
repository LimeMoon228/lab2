// lab2.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "lab2.h"
#include <cmath>

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);


int WIDTH = GetSystemMetrics(SM_CXSCREEN);
int HEIGHT = GetSystemMetrics(SM_CYSCREEN);
int MARGIN = 50;

double xMin = -2 * 3.14159265;
double xMax =  2 * 3.14159265;


void FillTrigPoints(POINT* points, int count, double (*func)(double))
{
    double xRange = xMax - xMin;
    for (int i = 0; i < count; ++i)
    {
        double x = xMin + i * xRange / (count - 1);
        double y = func(x);

        int px = MARGIN + (int)((x - xMin) / xRange * (WIDTH - 2 * MARGIN));
        int py = HEIGHT / 2 - (int) (y * (HEIGHT / 2 - MARGIN));

        points[i] = { px, py };
    }
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB2, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_LAB2));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_LAB2));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB2);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, L"Lab2--br#13", WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{

    static POINT sinPoints[100];
    static POINT cosPoints[100];
    

    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            
            HPEN hPenX = CreatePen(PS_SOLID, 2, RGB(255, 190, 11));
            SelectObject(hdc, hPenX);
            MoveToEx(hdc, MARGIN, HEIGHT / 2, NULL);
            LineTo(hdc, WIDTH - MARGIN, HEIGHT / 2);    // axis X, color: #ffbe0b 
            DeleteObject(hPenX);
            
            int arrowSize = WIDTH / 80;

            // axis X arrow
            MoveToEx(hdc, WIDTH - MARGIN, HEIGHT / 2, NULL);
            LineTo(hdc, WIDTH - MARGIN - arrowSize, HEIGHT / 2 - arrowSize);
            MoveToEx(hdc, WIDTH - MARGIN, HEIGHT / 2, NULL);
            LineTo(hdc, WIDTH - MARGIN - arrowSize, HEIGHT / 2 + arrowSize);

            HPEN hPenY = CreatePen(PS_SOLID, 2, RGB(255, 0, 110));
            SelectObject(hdc, hPenY);
            MoveToEx(hdc, WIDTH / 2, MARGIN, NULL);
            LineTo(hdc, WIDTH / 2, HEIGHT - MARGIN);    // axis Y, color: #ff006e 
            DeleteObject(hPenY);

            // axis Y arrow
            MoveToEx(hdc, WIDTH / 2, MARGIN, NULL);
            LineTo(hdc, WIDTH / 2 - arrowSize, MARGIN + arrowSize);
            MoveToEx(hdc, WIDTH / 2, MARGIN, NULL);
            LineTo(hdc, WIDTH / 2 + arrowSize, MARGIN + arrowSize);

            int count = 100;

            FillTrigPoints(sinPoints, count, sin);
            FillTrigPoints(cosPoints, count, cos);

            HPEN hPenSin = CreatePen(PS_DASH, 1, RGB(131, 56, 236));   // #8338ec 
            SelectObject(hdc, hPenSin);
            PolyBezier(hdc, sinPoints, count);
            DeleteObject(hPenSin);

            HPEN hPenCos = CreatePen(PS_DOT, 1, RGB(251, 86, 7));    // #fb5607
            SelectObject(hdc, hPenCos);
            PolyBezier(hdc, cosPoints, count);
            DeleteObject(hPenCos);

            // function graph legend
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(251, 86, 7));
            TextOut(hdc, MARGIN, MARGIN / 2, L"cos(x)", 6);
            SetTextColor(hdc, RGB(131, 56, 236));
            TextOut(hdc, MARGIN + 100, MARGIN / 2, L"sin(x)", 6);

            // axis legend
            SetTextColor(hdc, RGB(255, 190, 11));
            TextOut(hdc, WIDTH - MARGIN - 40, HEIGHT / 2 + 10, L"X", 1);

            SetTextColor(hdc, RGB(255, 0, 110));
            TextOut(hdc, WIDTH / 2 + 10, MARGIN, L"Y", 1);

            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    case WM_SIZE:
        WIDTH = LOWORD(lParam);
        HEIGHT = HIWORD(lParam);
        InvalidateRect(hWnd, NULL, TRUE);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
