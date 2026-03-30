#include "MainWindow.h"

#include <windows.h>

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    MainWindow app(hInstance);
    if (!app.Create(nCmdShow)) {
        MessageBoxW(nullptr, L"Main window could not be created.", L"Startup Error", MB_OK | MB_ICONERROR);
        return -1;
    }

    return app.MessageLoop();
}
