#include "SolarGUI.hpp"
#include <thread>
#include <chrono>
#include <cmath>

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    solar::App app(800, 600, L"Solar Graphics");

    float t = 0.0f;
    while (app.running()) {
        app.update();
        auto fb = app.pixels();
        std::fill(fb, fb + app.width() * app.height(), 0x202020);

        solar::drawRect(fb, app.width(), app.height(), 100, 100, 200, 100, 0xFF0000);
        solar::drawCircle(fb, app.width(), app.height(), 400, 300, 60, 0x00FF00);
        int lx0 = 100, ly0 = 500;
        int lx1 = 700, ly1 = 100 + (int)(50 * std::sin(t));
        solar::drawLine(fb, app.width(), app.height(), lx0, ly0, lx1, ly1, 0xFFFFFF);

        if (app.input().mouseDown) {
            int mx = app.input().mouseX;
            int my = app.input().mouseY;
            solar::drawCircle(fb, app.width(), app.height(), mx, my, 8, 0xFFFF00);
        }

        app.present();
        t += 0.05f;
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    return 0;
}
