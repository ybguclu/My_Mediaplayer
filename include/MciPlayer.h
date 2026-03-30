#pragma once

#include "IPlayer.h"

#include <string>

class MciPlayer final : public IPlayer {
public:
    MciPlayer();
    ~MciPlayer() override;

    bool Open(const std::wstring& filePath, std::wstring& errorMessage) override;
    bool Play(std::wstring& errorMessage) override;
    bool Pause(std::wstring& errorMessage) override;
    bool Stop(std::wstring& errorMessage) override;

    std::wstring CurrentFile() const override;

private:
    bool SendMciCommand(const std::wstring& command, std::wstring& errorMessage) const;
    void CloseCurrent();

    std::wstring alias_;
    std::wstring currentFile_;
    bool isOpen_{ false };
    bool isPaused_{ false };
};
