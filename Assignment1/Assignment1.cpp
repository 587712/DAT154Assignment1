// Assignment1.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "Assignment1.h"
#include <vector>
#include <random>
#include <iostream>
#include <conio.h>
#include <string>
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

class Bil {
public:
    int height = 50;
    int width = 100;
    POINT p;
    BOOL aust;
    Bil(BOOL a) {
        aust = a;
        if (aust) {
            p = { -150, 250 };
        }
        else p = { 550, -150 };
    }
};

std::vector<Bil> bilerAust;
std::vector<Bil> bilerSor;

double pn = 0;
double pw = 0;

unsigned seed = std::time(nullptr);
std::mt19937 engine(seed);
std::uniform_int_distribution<int> dist(1, 100);

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    InputDialog(HWND, UINT, WPARAM, LPARAM);

int flyttBil(HDC hdc, int state, Bil *bil) {
    HBRUSH dcbrush = (HBRUSH)::GetStockObject(DC_BRUSH);
    COLORREF yellow = RGB(255, 255, 0);
    SetDCBrushColor(hdc, yellow);
    HGDIOBJ hOrg = SelectObject(hdc, dcbrush);
    Bil* nextBil;
    
    if ((*bil).aust) {
        if (bil > bilerAust.data() && bil < bilerAust.data() + bilerAust.size()) {
            nextBil = bil - 1;
            if ((*bil).p.x + (*bil).width + 20 >= (*nextBil).p.x);
            else if ((*bil).p.x + (*bil).width < 500 || (*bil).p.x + (*bil).width > 505 || state < 100) (*bil).p.x += 3;
        }
        else if ((*bil).p.x + (*bil).width < 500 || (*bil).p.x + (*bil).width > 505 || state < 100) (*bil).p.x += 3;
        Rectangle(hdc, (*bil).p.x, (*bil).p.y, (*bil).p.x + (*bil).width, (*bil).p.y + (*bil).height);
    }
    else {
        if (bil > bilerSor.data() && bil < bilerSor.data() + bilerSor.size()) {
            nextBil = bil - 1;
            if ((*bil).p.y + (*bil).width + 20 >= (*nextBil).p.y);
            else if ((*bil).p.y + (*bil).width < 200 || (*bil).p.y + (*bil).width > 205 || (state >= 200 && state < 300)) (*bil).p.y += 3;
        }
        else if ((*bil).p.y + (*bil).width < 200 || (*bil).p.y + (*bil).width > 205 || (state >= 200 && state < 300)) (*bil).p.y += 3;
        Rectangle(hdc, (*bil).p.x, (*bil).p.y, (*bil).p.x + (*bil).height, (*bil).p.y + (*bil).width);
    }
    if ((*bil).p.x > 1500 || (*bil).p.y > 1500) {
        if ((*bil).aust) bilerAust.erase(bilerAust.begin());
        else bilerSor.erase(bilerSor.begin());
        return -1;
    }
    return 0;
}

void trafikklys(HDC hdc, int state) {
    HBRUSH dcbrush = (HBRUSH)::GetStockObject(DC_BRUSH);
    
    COLORREF black = RGB(0, 0, 0);
    COLORREF gray = RGB(50, 50, 50);
    COLORREF red = RGB(255, 0, 0);
    COLORREF yellow = RGB(255, 255, 0);
    COLORREF green = RGB(0, 255, 0);
    HGDIOBJ hOrg = SelectObject(hdc, dcbrush);
    
    SetDCBrushColor(hdc, black);
    Rectangle(hdc, 0, 200, 1500, 350);
    Rectangle(hdc, 500, 0, 650, 1500);
    
    // t1
    SetDCBrushColor(hdc, black);
    Rectangle(hdc, 400, 400, 450, 550);
    
    // t1 Red
    if (state < 200) SetDCBrushColor(hdc, red);
    else SetDCBrushColor(hdc, gray);
    Ellipse(hdc, 400, 400, 450, 450);
    
    // t1 Yellow
    if ((state >= 100 && state < 200) || (state >= 300 && state < 400)) SetDCBrushColor(hdc, yellow);
    else SetDCBrushColor(hdc, gray);
    Ellipse(hdc, 400, 450, 450, 500);

    // t1 Green
    if (state >= 200 && state < 300) SetDCBrushColor(hdc, green);
    else SetDCBrushColor(hdc, gray);
    Ellipse(hdc, 400, 500, 450, 550);

    // t2
    SetDCBrushColor(hdc, black);
    Rectangle(hdc, 300, 100, 450, 150);

    // t2 Red
    if (state >= 200 && state < 400) SetDCBrushColor(hdc, red);
    else SetDCBrushColor(hdc, gray);
    Ellipse(hdc, 400, 100, 450, 150);

    // t2 Yellow
    if ((state >= 100 && state < 200) || (state >= 300 && state < 400)) SetDCBrushColor(hdc, yellow);
    else SetDCBrushColor(hdc, gray);
    Ellipse(hdc, 350, 100, 400, 150);

    // t2 Green
    if (state < 100) SetDCBrushColor(hdc, green);
    else SetDCBrushColor(hdc, gray);
    Ellipse(hdc, 300, 100, 350, 150);

    // Cleanup
    SelectObject(hdc, hOrg);
    DeleteObject(dcbrush);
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
    LoadStringW(hInstance, IDC_ASSIGNMENT1, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_ASSIGNMENT1));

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
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ASSIGNMENT1));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_ASSIGNMENT1);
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

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG1), hWnd, InputDialog);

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
    static int state = 0;
    switch (message)
    {
    case WM_CREATE:
        SetTimer(hWnd, 0, 100, 0);
        break;
    case WM_TIMER:
        state++;
        state = state % 400;
        if (state % 10 == 0) {
            if (dist(engine) <= pn) bilerSor.emplace_back(FALSE);
            if (dist(engine) <= pw) bilerAust.emplace_back(TRUE);
        }
        InvalidateRect(hWnd, 0, TRUE);
        break;
    case WM_KEYDOWN:
    {
        switch (wParam) {
        case VK_UP:
            pn -= 10;
            break;
        case VK_DOWN:
            pn += 10;
            break;
        case VK_LEFT:
            pw -= 10;
            break;
        case VK_RIGHT:
            pw += 10;
            break;
        default:
            break;
        }
        if (pn > 100) pn = 100;
        else if (pn < 0) pn = 0;
        if (pw > 100) pw = 100;
        else if (pw < 0) pw = 0;
        break;
    }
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
            // TODO: Add any drawing code that uses hdc here...
            trafikklys(hdc, state);
            for (int i = 0; i < bilerAust.size(); i++) {
                i += flyttBil(hdc, state, &bilerAust.at(i));
            }
            for (int i = 0; i < bilerSor.size(); i++) {
                i += flyttBil(hdc, state, &bilerSor.at(i));
            }

            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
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

INT_PTR CALLBACK InputDialog(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    TCHAR inputBuffer[256];
    switch (message)
    {
    case WM_INITDIALOG:
    {
        HWND hSlider1 = GetDlgItem(hDlg, IDC_SLIDER1);
        HWND hSlider2 = GetDlgItem(hDlg, IDC_SLIDER2);

        SendMessage(hSlider1, TBM_SETRANGE, TRUE, MAKELPARAM(0, 100));
        SendMessage(hSlider2, TBM_SETRANGE, TRUE, MAKELPARAM(0, 100));

        SendMessage(hSlider1, TBM_SETPOS, TRUE, 50);
        SendMessage(hSlider2, TBM_SETPOS, TRUE, 50);

        return (INT_PTR)TRUE;
        break;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            HWND hSlider1 = GetDlgItem(hDlg, IDC_SLIDER1);
            HWND hSlider2 = GetDlgItem(hDlg, IDC_SLIDER2);

            int value1 = (int)SendMessage(hSlider1, TBM_GETPOS, 0, 0);
            int value2 = (int)SendMessage(hSlider2, TBM_GETPOS, 0, 0);

            wchar_t buffer[100];
            swprintf_s(buffer, L"Slider1: %d\nSlider2: %d", value1, value2);
            MessageBox(hDlg, buffer, L"Values", MB_OK);

            pw = value1;
            pn = value2;

            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}