#define  _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 温馨提示文本（宽字符）
const wchar_t* tips[] = {
    L"多喝水哦~", L"生日快乐！！", L"每天都要开开心心",
    L"按时吃饭", L"生日快乐！！", L"生日快乐！！",
    L"生日快乐！！", L"每天都要开开心心", L"生日快乐！！",
    L"黄伊琪同学", L"黄伊琪同学", L"早点休息",
    L"黄伊琪同学", L"别熬夜", L"黄伊琪同学",
    L"天冷了，多穿衣服"
};
const int tip_count = sizeof(tips) / sizeof(tips[0]);

// 背景色列表
COLORREF bg_colors[] = {
    RGB(255,182,193), RGB(173,216,230), RGB(144,238,144),
    RGB(230,230,250), RGB(255,255,224), RGB(221,160,221),
    RGB(255,127,80),  RGB(255,228,196), RGB(127,255,212),
    RGB(255,228,225), RGB(240,255,240), RGB(255,240,245),
    RGB(250,235,215)
};
const int color_count = sizeof(bg_colors) / sizeof(bg_colors[0]);


// 窗口过程
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static const wchar_t* tip_text;
    static COLORREF bg_color;

    switch (uMsg) {
    case WM_CREATE: {
        CREATESTRUCT* cs = (CREATESTRUCT*)lParam;
        tip_text = (const wchar_t*)cs->lpCreateParams;
        // 每个窗口独立随机选背景色
        bg_color = bg_colors[rand() % color_count];
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rect;
        GetClientRect(hwnd, &rect);
        // 填充背景
        HBRUSH hBrush = CreateSolidBrush(bg_color);
        FillRect(hdc, &rect, hBrush);
        DeleteObject(hBrush);
        // 绘制文本
        HFONT hFont = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            GB2312_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"微软雅黑");
        SelectObject(hdc, hFont);
        SetTextColor(hdc, RGB(0, 0, 0));
        SetBkMode(hdc, TRANSPARENT);
        DrawTextW(hdc, tip_text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(hFont);
        EndPaint(hwnd, &ps);
        break;
    }
    case WM_CLOSE:
        DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}


// 线程函数：每个线程独立初始化随机种子
DWORD WINAPI CreateWarmTipWindow(LPVOID lpParam) {
    // 每个线程用“线程ID+当前时间”做随机种子，避免重复
    srand((unsigned int)(time(NULL) ^ GetCurrentThreadId()));

    const wchar_t* tip = tips[rand() % tip_count];

    WNDCLASSEXW wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"WarmTipClass";
    RegisterClassExW(&wc);

    int screen_w = GetSystemMetrics(SM_CXSCREEN);
    int screen_h = GetSystemMetrics(SM_CYSCREEN);
    int win_w = 250;
    int win_h = 60;
    // 随机位置（增加范围，避免重叠）
    int x = rand() % (screen_w - win_w);
    int y = rand() % (screen_h - win_h);

    HWND hwnd = CreateWindowExW(
        0, L"WarmTipClass", L"温馨提示", WS_OVERLAPPEDWINDOW,
        x, y, win_w, win_h, NULL, NULL, GetModuleHandleW(NULL), (LPVOID)tip
    );

    ShowWindow(hwnd, SW_SHOW);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnregisterClassW(L"WarmTipClass", GetModuleHandleW(NULL));
    return 0;
}


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 弹窗数量（可调整）
    const int window_count = 300;
    HANDLE* threads = (HANDLE*)malloc(window_count * sizeof(HANDLE));
    if (threads == NULL) {
        MessageBoxW(NULL, L"内存分配失败", L"错误", MB_OK | MB_ICONERROR);
        return 1;
    }

    // 增加线程创建间隔（从5ms改为20ms，确保系统能处理）
    for (int i = 0; i < window_count; i++) {
        threads[i] = CreateThread(NULL, 0, CreateWarmTipWindow, NULL, 0, NULL);
        Sleep(20);
    }

    WaitForMultipleObjects(window_count, threads, TRUE, INFINITE);
    for (int i = 0; i < window_count; i++) {
        CloseHandle(threads[i]);
    }
    free(threads);

    return 0;
}