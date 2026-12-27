#include "Desert.hpp"

#include <Windows.h>
#include <minwindef.h>
#include <mmsystem.h>
#include <chrono>
#include <consoleapi2.h>
#include <cstring>
#include <libloaderapi.h>
#include <playsoundapi.h>
#include <wincon.h>
#include <winnt.h>

#include <string>
#include <thread>
#include <winuser.h>
#include "resource.h"

#define px(x, y) (x + y * WIDTH)

// clang-format off
const wchar_t desertBackground[] = L""
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓"
"███████████████████████████████████████████████████████████████████████████████████████████████████████████████████████▓"
"███████████████████████████████████████████████████████████████████████████████████████████████████████████████████████▓"
"███████████████████████████████████████████████████████████████████████████████████████████████████████████████████████▓"
"███████████████████████████████████████████████████████████████████████████████████████████████████████████████████████▓"
"███████████████████████████████████████████████████████████████████████████████████████████████████████████████████████▓"
"████████████████████████████████████▒██████████████████████████████████████████████████████████████████████████████████▓"
"████████████████████████████████████▒▒▒█████████████████████████████▒▒█████████████████████████████████████████████████▓"
"████████████████████████████████████▒░░▒▒▒████████████████████████▒▒▒▒▒▒███████████████████████████████████████████████▓"
"▒▒▒█████████████▒▒▒▒███████████▒██▒█▒░▒▒░▒▒▒████████████████████▒▒▒▒▒▒▒▒▒▒▒█████████████████████▒▒▒█████████████▒▒▒▒███▓"
"▒▒▒▒▒████████▒▒▒▒▒▒▒▒▒▒██████▒██▒██▒▒░░▒░░▒▒▒▒▒██████████████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒███████████████████▒▒▒▒▒████████▒▒▒▒▒▒▒▒▒▒▓"
"▒▒▒▒▒▒▒████▒▒▒▒▒▒▒▒▒▒▒▒▒█████▒██▒██▒▒▒░▒▒░▒▒░▒▒▒███████████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒█████████████████▒▒▒▒▒▒▒████▒▒▒▒▒▒▒▒▒▒▒▒▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██████████████▒░░▒░░░░░▒░░▒▒▒██████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒███████████████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒█▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒███▒██▒██▒██▒██▒█▒░░▒░▒▒░░▒░▒▒░▒▒▒█▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒████████████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██▒▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒███▒██▒██▒██▒██▒██▒▒░░▒░░▒░░▒░░▒░░▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒████████████████▒▒▒█▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██████▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██▒██▒██▒██▒██▒██▒██▒▒▒░▒▒░▒▒░▒▒░▒▒░▒▒░▒▒▒▒▒▒▒▒▒▒▒▒▒▒██▒▒▒███████████████████▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒██▒██▒██▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒██████████████████▒██▒█▒▒░▒▒░▒▒▒▒░░▒▒▒▒▒░▒▒▒▒▒▒▒▒▒█████████▒▒▒▒▒▒▒██████████████████▒▒▒▒▒▒▒▒▒▒▒▒██████████▓"
"█████████████▒▒▒▒▒▒▒▒▒▒▒▒▒▒█████████▒▒▒▒▒▒███▒▒▒▒▒▒▒▒████████▒▒▒▒▒▒██████████████████▒▒▒▒▒▒██████████████████▒▒▒▒▒▒▒▒▒▒▓"
"███████████████████████████████████████████████████████████████████████████████████████████████████████████████████████▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▓"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒"
"░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░▒"
"░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░"
"░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░"
" ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░ ░░░ ░"
"▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒"
;

// const size_t waligie_spr_H = 4;
// const size_t waligie_spr_W = 6;
// const wchar_t waligie_spr[] = 
// L""
// "▄ oo ▄"
// "██C▄██"
// " ▓▓▓  "
// "  ▓▓  "
// ;

const size_t waligie_spr_H = 3;
const size_t waligie_spr_W = 3;
const wchar_t waligie_spr[] = 
L""
"WIL"
"IGI"
" E "
;

// clang-format on

const std::wstring desertTexts[] = {
    L"welcome to desert!",
    L"maybe hell was better..",
    L"or not",
    L"you can't leave f00l!", // Only displayed when touching walls. 2 → 4.
    L"you still here? press restart",
    L"you'll be here for 5000 seconds? its not",
    L"going to prove anything",
    L"really? still here? boo hoo. you must",
    L"be a real loser",
    L"5 minutes? you're probably on the",
    L"toilet",
    L"ahhhh my heart *dies*",
    L"CUTMANMIKEOWNZPUDDING",
    L"",
};

wchar_t desertCounterLine[23] = L"time until death: 5000";
size_t desertTextCurrent = 0;
int desertCounter = 5000;
const int floor_y = 28;
bool textFool = false;

Desert::Desert() : quit(false), console_handle(nullptr), buffer(0) {
    console_handle = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL,
                                               CONSOLE_TEXTMODE_BUFFER, NULL);
    SetConsoleActiveScreenBuffer(console_handle);
}
struct Waligie {
    float x = 120.f / 2.f;
    float y = 25.f;
    float vx = 0.f;
    float vy = 0.f;
    const float g = 9.8 / 50.f;
    const float jump_strength = -2.5f;
    bool on_floor = false;

} waligie;

void updateDesertDeathText();
HRSRC wav_hResInfo = nullptr;
HGLOBAL wav_hRes = nullptr;

void loadWav() {
    HMODULE hInst = nullptr;
    // It's funny how it can't find the resource without MAKEINTRESOURCE and an integer ID for some
    // reason, but okay, I guess.
    wav_hResInfo = FindResourceW(hInst, MAKEINTRESOURCEW(IDI_WAV_CLICK), L"WAVE");
    if (wav_hResInfo == NULL) { exit(0); }
    wav_hRes = LoadResource(hInst, wav_hResInfo);
}

bool playWav() {
    LPWSTR lpRes = (LPWSTR)LockResource(wav_hRes);
    BOOL bRtn = FALSE;
    if (lpRes != NULL) {
        bRtn = sndPlaySoundW(lpRes, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
        UnlockResource(wav_hRes);
    } else
        bRtn = 0;
    return bRtn;
}

void unloadWav() { FreeResource(wav_hRes); }

void deathTimer() {
    while (desertCounter > 0) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        --desertCounter;
        playWav();
        updateDesertDeathText();
    }
    return;
}

void processPhysics() {
    if (!waligie.on_floor)
        waligie.vy += waligie.g;
    else
        waligie.vy = 0;
    waligie.y += waligie.vy;
    waligie.x += waligie.vx;

    if (waligie.y >= floor_y) {
        waligie.y -= waligie.y - floor_y;
        waligie.on_floor = true;
    }
    if (waligie.y < floor_y) { waligie.on_floor = false; }

    if (waligie.y > 29) waligie.y = 29;
    if (waligie.y < (waligie_spr_H)) waligie.y = waligie_spr_H;
    if (waligie.x > 120 - waligie_spr_W) {
        waligie.x = 0;
        if (desertCounter > 4390) textFool = true;
    }
    if (waligie.x < 0) {
        waligie.x = 120 - waligie_spr_W;
        if (desertCounter > 4390) textFool = true;
    }
}

bool i_jump = false;
int i_dir = 0;
bool i_exit = false;

void input() {
    while (desertCounter > 0) {
        if (GetKeyState(VK_SPACE) & 0x8000) i_jump = true;
        if (GetKeyState(VK_LEFT) & 0x8000) i_dir = -1;
        if (GetKeyState(VK_RIGHT) & 0x8000) i_dir = 1;
        if (GetKeyState(VK_ESCAPE) & 0x8000) i_exit = true;
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
}

void handleInput() {
    if (i_jump) {
        if (waligie.on_floor) {
            waligie.vy = waligie.jump_strength;
            waligie.on_floor = false;
        }
        i_jump = false;
    }
    if (i_exit) desertCounter = 0;
    waligie.vx = 1.3f * i_dir;
    i_dir = 0;
}

void Desert::Process() {
    loadWav();
    std::jthread timer(deathTimer);
    std::jthread inputthread(input);
    while (!Quit()) {
        handleInput();
        processPhysics();
        bufferWriteBackground();
        bufferWriteDeathText();
        bufferWriteStaticText();
        bufferWriteWaligie();
        DWORD written{0};
        WriteConsoleOutputCharacterW(console_handle, buffer, WIDTH * HEIGHT, {0, 0}, &written);
        if (desertCounter <= 0) { quit = true; }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    unloadWav();
}

void updateDesertDeathText() {
    std::wstring cntStr = std::to_wstring(desertCounter);
    if (cntStr.size() < 4) {
        std::wstring spaces(4 - cntStr.size(), L' ');
        cntStr.insert(0, spaces);
    }
    std::memcpy(&desertCounterLine[18], cntStr.c_str(), sizeof(wchar_t) * 4);
}

void Desert::bufferWriteDeathText() {
    std::memcpy(&buffer[px(0, 1)], desertCounterLine, sizeof(desertCounterLine) - 2);
}

void Desert::bufferWriteStaticText() {
    // clang-format off
    if (desertCounter <= 4995 && desertTextCurrent == 0)  {desertTextCurrent += 1;   textFool = false;}
    if (desertCounter <= 4990 && desertTextCurrent == 1)  {desertTextCurrent += 1;   textFool = false;}
    if (desertCounter <= 4980 && desertTextCurrent == 2)  {desertTextCurrent += 2;   textFool = false;}
    if (desertCounter <= 4975 && desertTextCurrent == 4)  {desertTextCurrent += 1;   textFool = false;}
    if (desertCounter <= 4950 && desertTextCurrent == 5)  {desertTextCurrent += 2;   textFool = false;}
    if (desertCounter <= 4700 && desertTextCurrent == 7)  {desertTextCurrent += 2;   textFool = false;}
    if (desertCounter <= 4400 && desertTextCurrent == 9)  {desertTextCurrent += 2;   textFool = false;}
    if (desertCounter <= 4391 && desertTextCurrent == 11) {desertTextCurrent += 1;   textFool = false;}
    if (desertCounter <= 4390 && desertTextCurrent == 12) {desertTextCurrent += 1;   textFool = false;}
    // clang-format on
    if (textFool)
        std::memcpy(&buffer[px(6, 6)], desertTexts[3].c_str(),
                    desertTexts[3].size() * sizeof(wchar_t));
    else {
        switch (desertTextCurrent) {
        case 5:
        case 7:
        case 9:
            std::memcpy(&buffer[px(6, 7)], desertTexts[desertTextCurrent + 1].c_str(),
                        desertTexts[desertTextCurrent + 1].size() * sizeof(wchar_t));
        default:
            std::memcpy(&buffer[px(6, 6)], desertTexts[desertTextCurrent].c_str(),
                        desertTexts[desertTextCurrent].size() * sizeof(wchar_t));
            break;
        }
    }
}

void Desert::bufferWriteBackground() { std::memcpy(&buffer, desertBackground, WIDTH * HEIGHT * 2); }

void Desert::bufferWriteWaligie() {
    for (size_t i = 0; i < waligie_spr_H; i++) {
        std::memcpy(&buffer[px(static_cast<size_t>(waligie.x), static_cast<size_t>(waligie.y - i))],
                    waligie_spr + (waligie_spr_H - 1 - i) * waligie_spr_W, waligie_spr_W * 2);
    }
}
