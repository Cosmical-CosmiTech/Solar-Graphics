#include "SolarGUI.hpp"
#include <algorithm>
#include <cmath>

namespace solar {

    LRESULT CALLBACK App::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        App* app = reinterpret_cast<App*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
        switch (msg) {
        case WM_DESTROY: PostQuitMessage(0); return 0;
        case WM_MOUSEMOVE:
            if (app) { app->inputState.mouseX = GET_X_LPARAM(lParam); app->inputState.mouseY = GET_Y_LPARAM(lParam); }
            break;
        case WM_LBUTTONDOWN: if (app) app->inputState.mouseDown = true; break;
        case WM_LBUTTONUP: if (app) app->inputState.mouseDown = false; break;
        case WM_KEYDOWN: if (app && wParam < 256) app->inputState.keys[wParam] = true; break;
        case WM_KEYUP: if (app && wParam < 256) app->inputState.keys[wParam] = false; break;
        }
        return DefWindowProc(hWnd, msg, wParam, lParam);
    }

    App::App(int width, int height, const wchar_t* title) : w(width), h(height), fb(width* height) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.lpfnWndProc = WndProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"SolarWin";
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        RegisterClassExW(&wc);

        hwnd = CreateWindowExW(0, L"SolarWin", title, WS_OVERLAPPEDWINDOW | WS_VISIBLE,
            CW_USEDEFAULT, CW_USEDEFAULT, w, h, nullptr, nullptr, wc.hInstance, nullptr);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)this);
        hdc = GetDC(hwnd);

        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        bmi.bmiHeader.biSizeImage = w * h * 4;

        std::fill(std::begin(inputState.keys), std::end(inputState.keys), false);
        inputState.mouseX = 0;
        inputState.mouseY = 0;
        inputState.mouseDown = false;
    }

    App::~App() {
        ReleaseDC(hwnd, hdc);
        DestroyWindow(hwnd);
    }

    bool App::running() {
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return false;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return true;
    }

    void App::update() {}

    uint32_t* App::pixels() { return fb.data(); }

    void App::present() {
        StretchDIBits(hdc, 0, 0, w, h, 0, 0, w, h, fb.data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
    }

    int App::width() const { return w; }
    int App::height() const { return h; }
    InputState App::input() const { return inputState; }

    void drawRect(uint32_t* fb, int w, int h, int x, int y, int rw, int rh, uint32_t color) {
        int x0 = std::max(0, x);
        int y0 = std::max(0, y);
        int x1 = std::min(w, x + rw);
        int y1 = std::min(h, y + rh);
        for (int py = y0; py < y1; ++py)
            for (int px = x0; px < x1; ++px)
                fb[py * w + px] = color;
    }

    void drawCircle(uint32_t* fb, int w, int h, int cx, int cy, int r, uint32_t color) {
        int x0 = std::max(0, cx - r);
        int y0 = std::max(0, cy - r);
        int x1 = std::min(w - 1, cx + r);
        int y1 = std::min(h - 1, cy + r);
        int rr = r * r;
        for (int py = y0; py <= y1; ++py) {
            for (int px = x0; px <= x1; ++px) {
                int dx = px - cx;
                int dy = py - cy;
                if (dx * dx + dy * dy <= rr) fb[py * w + px] = color;
            }
        }
    }

    void drawLine(uint32_t* fb, int w, int h, int x0, int y0, int x1, int y1, uint32_t color) {
        int dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
        int dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
        int err = dx + dy;
        while (true) {
            if ((unsigned)x0 < (unsigned)w && (unsigned)y0 < (unsigned)h) fb[y0 * w + x0] = color;
            if (x0 == x1 && y0 == y1) break;
            int e2 = 2 * err;
            if (e2 >= dy) { err += dy; x0 += sx; }
            if (e2 <= dx) { err += dx; y0 += sy; }
        }
    }

}
