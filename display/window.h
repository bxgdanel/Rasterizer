#pragma once
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <cstdint>

class Window{
    public:
    Window(const wchar_t* title,int width,int height);
    ~Window();

    bool ProcessMessages();

    void DrawBuffer(const uint32_t* buffer, int bufferWidth, int bufferHeight);

    int GetWidth(){ return m_width;}
    int GetHeight(){return m_height;}

    private:
    static LRESULT CALLBACK WindowProc(HWND hwnd,UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

    HINSTANCE m_hInstance;
    HWND m_hwnd;
    int m_width;
    int m_height;
    bool m_running;
    BITMAPINFO m_bmi;
};