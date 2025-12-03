#pragma once
#define NOMINMAX
#include <windows.h>
#include <vector>
#include <cstdint>

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
#endif

namespace solar {

    struct InputState {
        bool keys[256];
        int mouseX, mouseY;
        bool mouseDown;
    };

    class App {
    public:
        App(int width, int height, const wchar_t* title);
        ~App();

        bool running();
        void update();
        uint32_t* pixels();
        void present();

        int width() const;
        int height() const;
        InputState input() const;

    private:
        HWND hwnd;
        HDC hdc;
        int w, h;
        BITMAPINFO bmi;
        std::vector<uint32_t> fb;
        InputState inputState;

        static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    };

    void drawRect(uint32_t* fb, int w, int h, int x, int y, int rw, int rh, uint32_t color);
    void drawCircle(uint32_t* fb, int w, int h, int cx, int cy, int r, uint32_t color);
    void drawLine(uint32_t* fb, int w, int h, int x0, int y0, int x1, int y1, uint32_t color);

}
