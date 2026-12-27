#pragma once

#define NOMINMAX
#include <Windows.h>

class Desert {
  public:
    Desert();
    ~Desert() = default;

    void Process();
    bool Quit() { return quit; }

  private:
    static constexpr int WIDTH = 120;
    static constexpr int HEIGHT = 30;

    bool quit = false;

    HANDLE console_handle = nullptr;
    wchar_t buffer[WIDTH * HEIGHT] = {};
    void bufferWriteDeathText();
    void bufferWriteStaticText();
    void bufferWriteBackground();
    void bufferWriteWaligie();
    // void input();
    // void handleInput();
};