#pragma once

#include "IPlayer.h"

#include <memory>
#include <string>

#include <commctrl.h>
#include <windows.h>

class MainWindow {
public:
    explicit MainWindow(HINSTANCE instance);
    ~MainWindow() = default;

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;

    bool Create(int nCmdShow);
    int MessageLoop() const;

private:
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

    LRESULT HandleMessage(UINT message, WPARAM wParam, LPARAM lParam);
    void OnCreate();
    void OnSize();
    void OnCommand(WORD id);
    void OnHScroll(HWND source);
    void OnDestroy();

    void CreateControls();
    void LayoutControls(int clientWidth, int clientHeight) const;

    void OpenFile();
    void HandlePlay();
    void HandlePause();
    void HandleStop();

    void UpdateNowPlayingText(const std::wstring& text) const;
    void UpdateFileText(const std::wstring& filePath) const;
    void UpdateStatusText(const std::wstring& statusText) const;
    void ShowError(const std::wstring& title, const std::wstring& message) const;

    HINSTANCE instance_{ nullptr };
    HWND hwnd_{ nullptr };

    HWND nowPlayingLabel_{ nullptr };
    HWND filePathLabel_{ nullptr };
    HWND openButton_{ nullptr };
    HWND playButton_{ nullptr };
    HWND pauseButton_{ nullptr };
    HWND stopButton_{ nullptr };
    HWND volumeSlider_{ nullptr };
    HWND seekSlider_{ nullptr };
    HWND statusBar_{ nullptr };

    std::unique_ptr<IPlayer> player_;
};
