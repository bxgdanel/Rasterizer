#include "window.h"
#include <iostream>
Window::Window(const wchar_t* title, int width, int height)
:m_hInstance(GetModuleHandle(nullptr)),
m_hwnd(nullptr),
m_width(width),
m_height(height),
m_running(true)
{
    const wchar_t* CLASS_NAME = L"RenderWindow";

    WNDCLASS wc ={};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = m_hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr,IDC_ARROW);

    RegisterClass(&wc);

    RECT rect = {0,0,m_width,m_height};
    DWORD style = WS_OVERLAPPEDWINDOW;
    AdjustWindowRect(&rect,style,false);

    m_hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        title,
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr,
        nullptr,
        m_hInstance,
        this
    );

    if(m_hwnd == nullptr)
        std::cout<<GetLastError();
    ShowWindow(m_hwnd,SW_SHOW);

}

Window::~Window(){
    if(m_hwnd)
        DestroyWindow(m_hwnd);
}

bool Window::ProcessMessages(){
    MSG msg = {};
    while(PeekMessage(&msg,nullptr,0,0,PM_REMOVE)){
        if(msg.message == WM_QUIT)
            m_running = false;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return m_running;
}

void Window::DrawBuffer(const uint32_t* buffer, int bufferWidth,int bufferHeight){

    m_bmi = {};
    m_bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    m_bmi.bmiHeader.biWidth       = bufferWidth;
    m_bmi.bmiHeader.biHeight      = -bufferHeight; 
    m_bmi.bmiHeader.biPlanes      = 1;
    m_bmi.bmiHeader.biBitCount    = 32;       
    m_bmi.bmiHeader.biCompression = BI_RGB;
    HDC hdc = GetDC(m_hwnd);


    int result = StretchDIBits(
        hdc,
        0,0,m_width,m_height,
        0,0,bufferWidth,bufferHeight,
        buffer,
        &m_bmi,
        DIB_RGB_COLORS,
        SRCCOPY
    );

    if (result == 0 || result == GDI_ERROR) {
        std::cout<<"Apel stretchdibits:"<<result;
}
    ReleaseDC(m_hwnd,hdc);
}

LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    Window* pThis = nullptr;

    if (uMsg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = reinterpret_cast<Window*>(pCreate->lpCreateParams);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));

        pThis->m_hwnd = hwnd;
    } else {
        pThis = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    if (pThis) {
        return pThis->HandleMessage(uMsg, wParam, lParam);
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

LRESULT Window::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_SIZE:
        if(LOWORD(lParam) >0 && HIWORD(lParam) > 0){
        m_width  = LOWORD(lParam);
        m_height = HIWORD(lParam);
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(m_hwnd, uMsg, wParam, lParam);
}