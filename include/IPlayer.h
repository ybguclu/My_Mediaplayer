#pragma once

#include <string>

class IPlayer {
public:
    virtual ~IPlayer() = default;

    virtual bool Open(const std::wstring& filePath, std::wstring& errorMessage) = 0;
    virtual bool Play(std::wstring& errorMessage) = 0;
    virtual bool Pause(std::wstring& errorMessage) = 0;
    virtual bool Stop(std::wstring& errorMessage) = 0;

    virtual std::wstring CurrentFile() const = 0;
};
