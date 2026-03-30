#include "MciPlayer.h"

#include <mmsystem.h>
#include <iterator>

#pragma comment(lib, "winmm.lib")

namespace {
constexpr wchar_t kPlayerAlias[] = L"MediaPlayerAlias";
}

MciPlayer::MciPlayer() : alias_(kPlayerAlias) {}

MciPlayer::~MciPlayer() {
    CloseCurrent();
}

bool MciPlayer::Open(const std::wstring& filePath, std::wstring& errorMessage) {
    CloseCurrent();

    // NOTE: İlk sürümde MCI ile WAV odaklı ilerliyoruz.
    // TODO: Gelişmiş formatlar için backend strateji yapısı eklenebilir.
    const std::wstring command =
        L"open \"" + filePath + L"\" type waveaudio alias " + alias_;

    if (!SendMciCommand(command, errorMessage)) {
        return false;
    }

    currentFile_ = filePath;
    isOpen_ = true;
    isPaused_ = false;
    return true;
}

bool MciPlayer::Play(std::wstring& errorMessage) {
    if (!isOpen_) {
        errorMessage = L"Önce bir ses dosyası açın.";
        return false;
    }

    const std::wstring command = isPaused_ ? (L"resume " + alias_) : (L"play " + alias_);

    if (!SendMciCommand(command, errorMessage)) {
        return false;
    }

    isPaused_ = false;
    return true;
}

bool MciPlayer::Pause(std::wstring& errorMessage) {
    if (!isOpen_) {
        errorMessage = L"Duraklatmak için önce dosya açılmalı.";
        return false;
    }

    if (!SendMciCommand(L"pause " + alias_, errorMessage)) {
        return false;
    }

    isPaused_ = true;
    return true;
}

bool MciPlayer::Stop(std::wstring& errorMessage) {
    if (!isOpen_) {
        errorMessage = L"Durdurmak için önce dosya açılmalı.";
        return false;
    }

    if (!SendMciCommand(L"stop " + alias_, errorMessage)) {
        return false;
    }

    // Stop sonrası başa sarma davranışı
    if (!SendMciCommand(L"seek " + alias_ + L" to start", errorMessage)) {
        return false;
    }

    isPaused_ = false;
    return true;
}

std::wstring MciPlayer::CurrentFile() const {
    return currentFile_;
}

bool MciPlayer::SendMciCommand(const std::wstring& command, std::wstring& errorMessage) const {
    const MCIERROR result = mciSendStringW(command.c_str(), nullptr, 0, nullptr);
    if (result == 0) {
        errorMessage.clear();
        return true;
    }

    wchar_t errorText[256]{};
    if (mciGetErrorStringW(result, errorText, static_cast<UINT>(std::size(errorText)))) {
        errorMessage = errorText;
    } else {
        errorMessage = L"Bilinmeyen MCI hatası.";
    }
    return false;
}

void MciPlayer::CloseCurrent() {
    if (!isOpen_) {
        return;
    }

    std::wstring errorMessage;
    SendMciCommand(L"close " + alias_, errorMessage);

    isOpen_ = false;
    isPaused_ = false;
    currentFile_.clear();
}
