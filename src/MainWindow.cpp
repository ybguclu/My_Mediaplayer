#include "MainWindow.h"

#include "MciPlayer.h"
#include "resource.h"

#include <algorithm>
#include <array>
#include <commdlg.h>
#include <string>

#pragma comment(lib, "comctl32.lib")

namespace {
constexpr wchar_t kWindowClassName[] = L"MyMediaPlayerMainWindow";
constexpr wchar_t kWindowTitle[] = L"My Media Player (Win32)";
}

MainWindow::MainWindow(HINSTANCE instance)
    : instance_(instance), player_(std::make_unique<MciPlayer>()) {}

bool MainWindow::Create(int nCmdShow) {
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_BAR_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icc);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainWindow::WindowProc;
    wc.hInstance = instance_;
    wc.lpszClassName = kWindowClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hIconSm = LoadIconW(nullptr, IDI_APPLICATION);

    if (!RegisterClassExW(&wc)) {
        return false;
    }

    hwnd_ = CreateWindowExW(
        0,
        kWindowClassName,
        kWindowTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        900,
        520,
        nullptr,
        LoadMenuW(instance_, MAKEINTRESOURCEW(IDR_MAINMENU)),
        instance_,
        this);

    if (!hwnd_) {
        return false;
    }

    ShowWindow(hwnd_, nCmdShow);
    UpdateWindow(hwnd_);
    return true;
}

int MainWindow::MessageLoop() const {
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK MainWindow::WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        auto* createStruct = reinterpret_cast<CREATESTRUCTW*>(lParam);
        auto* self = static_cast<MainWindow*>(createStruct->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        self->hwnd_ = hwnd;
    }

    auto* self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (self) {
        return self->HandleMessage(message, wParam, lParam);
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

LRESULT MainWindow::HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        OnCreate();
        return 0;
    case WM_SIZE:
        OnSize();
        return 0;
    case WM_COMMAND:
        OnCommand(LOWORD(wParam));
        return 0;
    case WM_HSCROLL:
        OnHScroll(reinterpret_cast<HWND>(lParam));
        return 0;
    case WM_DESTROY:
        OnDestroy();
        return 0;
    default:
        return DefWindowProcW(hwnd_, message, wParam, lParam);
    }
}

void MainWindow::OnCreate() {
    CreateControls();
    UpdateNowPlayingText(L"Now Playing: (none)");
    UpdateFileText(L"No file selected.");
    UpdateStatusText(L"Ready");
}

void MainWindow::OnSize() {
    RECT rect{};
    GetClientRect(hwnd_, &rect);
    LayoutControls(rect.right - rect.left, rect.bottom - rect.top);
}

void MainWindow::OnCommand(WORD id) {
    switch (id) {
    case IDM_FILE_OPEN:
    case IDC_BTN_OPEN:
        OpenFile();
        break;
    case IDM_FILE_EXIT:
        DestroyWindow(hwnd_);
        break;
    case IDM_HELP_ABOUT:
        MessageBoxW(
            hwnd_,
            L"My Media Player\nWin32 API temel sürüm\n(C) 2026",
            L"About",
            MB_OK | MB_ICONINFORMATION);
        break;
    case IDC_BTN_PLAY:
        HandlePlay();
        break;
    case IDC_BTN_PAUSE:
        HandlePause();
        break;
    case IDC_BTN_STOP:
        HandleStop();
        break;
    default:
        break;
    }
}

void MainWindow::OnHScroll(HWND source) {
    if (source == volumeSlider_) {
        const auto pos = static_cast<int>(SendMessageW(volumeSlider_, TBM_GETPOS, 0, 0));
        std::wstring text = L"Volume: " + std::to_wstring(pos) + L"%";
        UpdateStatusText(text + L" (placeholder)");
        // TODO: MCI setaudio ile gerçek ses seviyesi uygulaması bağlanacak.
    } else if (source == seekSlider_) {
        UpdateStatusText(L"Seek bar moved (placeholder)");
        // TODO: Oynatma konumu sorgulama ve seek desteği eklenecek.
    }
}

void MainWindow::OnDestroy() {
    PostQuitMessage(0);
}

void MainWindow::CreateControls() {
    nowPlayingLabel_ = CreateWindowExW(
        0,
        L"STATIC",
        L"",
        WS_CHILD | WS_VISIBLE,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_STATIC_NOWPLAYING),
        instance_,
        nullptr);

    filePathLabel_ = CreateWindowExW(
        0,
        L"STATIC",
        L"",
        WS_CHILD | WS_VISIBLE | SS_PATHELLIPSIS,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_STATIC_FILENAME),
        instance_,
        nullptr);

    openButton_ = CreateWindowExW(
        0,
        L"BUTTON",
        L"Open",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_BTN_OPEN),
        instance_,
        nullptr);

    playButton_ = CreateWindowExW(
        0,
        L"BUTTON",
        L"Play",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_BTN_PLAY),
        instance_,
        nullptr);

    pauseButton_ = CreateWindowExW(
        0,
        L"BUTTON",
        L"Pause",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_BTN_PAUSE),
        instance_,
        nullptr);

    stopButton_ = CreateWindowExW(
        0,
        L"BUTTON",
        L"Stop",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_BTN_STOP),
        instance_,
        nullptr);

    volumeSlider_ = CreateWindowExW(
        0,
        TRACKBAR_CLASSW,
        L"",
        WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_SLIDER_VOLUME),
        instance_,
        nullptr);
    SendMessageW(volumeSlider_, TBM_SETRANGE, TRUE, MAKELPARAM(0, 100));
    SendMessageW(volumeSlider_, TBM_SETPOS, TRUE, 75);

    seekSlider_ = CreateWindowExW(
        0,
        TRACKBAR_CLASSW,
        L"",
        WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_SLIDER_SEEK),
        instance_,
        nullptr);
    SendMessageW(seekSlider_, TBM_SETRANGE, TRUE, MAKELPARAM(0, 100));
    SendMessageW(seekSlider_, TBM_SETPOS, TRUE, 0);

    statusBar_ = CreateWindowExW(
        0,
        STATUSCLASSNAMEW,
        nullptr,
        WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
        0,
        0,
        0,
        0,
        hwnd_,
        reinterpret_cast<HMENU>(IDC_STATUSBAR),
        instance_,
        nullptr);

    SendMessageW(statusBar_, SB_SETTEXTW, 0, reinterpret_cast<LPARAM>(L"Ready"));
}

void MainWindow::LayoutControls(int clientWidth, int clientHeight) const {
    SendMessageW(statusBar_, WM_SIZE, 0, 0);

    RECT statusRect{};
    GetWindowRect(statusBar_, &statusRect);
    const int statusHeight = statusRect.bottom - statusRect.top;

    const int margin = 16;
    const int spacing = 10;
    const int contentWidth = std::max(0, clientWidth - (2 * margin));

    int y = margin;
    MoveWindow(nowPlayingLabel_, margin, y, contentWidth, 24, TRUE);

    y += 28;
    MoveWindow(filePathLabel_, margin, y, contentWidth, 24, TRUE);

    y += 36;
    MoveWindow(seekSlider_, margin, y, contentWidth, 36, TRUE);

    y += 48;
    const int buttonWidth = 100;
    const int buttonHeight = 30;
    const int totalButtonWidth = buttonWidth * 4 + spacing * 3;
    int startX = margin;
    if (contentWidth > totalButtonWidth) {
        startX = margin + (contentWidth - totalButtonWidth) / 2;
    }

    MoveWindow(openButton_, startX, y, buttonWidth, buttonHeight, TRUE);
    MoveWindow(playButton_, startX + (buttonWidth + spacing), y, buttonWidth, buttonHeight, TRUE);
    MoveWindow(pauseButton_, startX + 2 * (buttonWidth + spacing), y, buttonWidth, buttonHeight, TRUE);
    MoveWindow(stopButton_, startX + 3 * (buttonWidth + spacing), y, buttonWidth, buttonHeight, TRUE);

    y += buttonHeight + 26;
    MoveWindow(volumeSlider_, margin, y, contentWidth, 36, TRUE);

    if (y + 40 > clientHeight - statusHeight) {
        MoveWindow(volumeSlider_, margin, clientHeight - statusHeight - 50, contentWidth, 36, TRUE);
    }
}

void MainWindow::OpenFile() {
    std::array<wchar_t, MAX_PATH> filePath{};

    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd_;
    ofn.lpstrFile = filePath.data();
    ofn.nMaxFile = static_cast<DWORD>(filePath.size());
    ofn.lpstrFilter = L"Wave Files (*.wav)\0*.wav\0All Files (*.*)\0*.*\0\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (!GetOpenFileNameW(&ofn)) {
        return;
    }

    std::wstring errorMessage;
    if (!player_->Open(filePath.data(), errorMessage)) {
        ShowError(L"Open failed", errorMessage);
        UpdateStatusText(L"Open failed");
        return;
    }

    UpdateFileText(filePath.data());
    UpdateNowPlayingText(L"Now Playing: " + std::wstring(filePath.data()));
    UpdateStatusText(L"File opened successfully");
}

void MainWindow::HandlePlay() {
    std::wstring errorMessage;
    if (!player_->Play(errorMessage)) {
        ShowError(L"Play failed", errorMessage);
        UpdateStatusText(L"Play failed");
        return;
    }

    UpdateStatusText(L"Playing");
}

void MainWindow::HandlePause() {
    std::wstring errorMessage;
    if (!player_->Pause(errorMessage)) {
        ShowError(L"Pause failed", errorMessage);
        UpdateStatusText(L"Pause failed");
        return;
    }

    UpdateStatusText(L"Paused");
}

void MainWindow::HandleStop() {
    std::wstring errorMessage;
    if (!player_->Stop(errorMessage)) {
        ShowError(L"Stop failed", errorMessage);
        UpdateStatusText(L"Stop failed");
        return;
    }

    UpdateStatusText(L"Stopped");
}

void MainWindow::UpdateNowPlayingText(const std::wstring& text) const {
    SetWindowTextW(nowPlayingLabel_, text.c_str());
}

void MainWindow::UpdateFileText(const std::wstring& filePath) const {
    const std::wstring text = L"Selected file: " + filePath;
    SetWindowTextW(filePathLabel_, text.c_str());
}

void MainWindow::UpdateStatusText(const std::wstring& statusText) const {
    SendMessageW(statusBar_, SB_SETTEXTW, 0, reinterpret_cast<LPARAM>(statusText.c_str()));
}

void MainWindow::ShowError(const std::wstring& title, const std::wstring& message) const {
    MessageBoxW(hwnd_, message.c_str(), title.c_str(), MB_OK | MB_ICONERROR);
}
