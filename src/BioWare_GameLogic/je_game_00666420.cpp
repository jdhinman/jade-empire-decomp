// Function: je_game_00666420
// Address:  0x00666420 (823 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:52:45.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666420
/*
 * Notes:
 * CInputManager::PollDevices updates all active DirectInput8 input devices (keyboard, mouse, joystick) and polls connected gamepads once per frame in BioWare_GameLogic.cpp, returning 1 if a primary gamepad is active and connected or 0 otherwise.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX, CInputManager*):
 *   +0x000: unsigned char m_keyState[256] (current keyboard buffer)
 *   +0x100: unsigned char m_prevKeyState[256] (previous frame keyboard buffer)
 *   +0x200 / +0x210: DMouseState m_prevMouseState / m_mouseState (16 bytes each)
 *   +0x46c: unsigned char m_joyState[80] (DIJOYSTATE buffer)
 *   +0x4c4 / +0x4c8 / +0x4cc: IDirectInputDevice8* m_pKeyboard, m_pMouse, m_pJoystick
 *   +0x4d0: CGamepadDevice m_gamepads[4] (stride 0x33a8; +0x32f8 m_bConnected, +0x3308 m_pDevice)
 *   +0xd370 / +0xd374 / +0xd37c: m_nPrimaryPadIdx, m_nSecondaryPadIdx, m_nGamepadCount
 *   +0xeaa4 / +0xeaa8: m_nPollCount, m_fElapsedTime
 * 
 * Algorithm & Side Effects:
 * Clamps g_fFrameRate from 0.0f to 1e-6f (0x358637bd), computes m_fElapsedTime = (float)(m_nPollCount++) / g_fFrameRate, copies m_keyState to m_prevKeyState, then polls keyboard, mouse, and joystick via COM vtable slots (+0x64 Poll, +0x24 GetDeviceState, +0x34 SetCooperativeLevel, +0x1c Acquire). On DIERR_INPUTLOST (0x8007001e) or DIERR_NOTACQUIRED (0x8007000c) with non-null g_hMainWnd, resets cooperative level (5 for keyboard/joystick, 6 for mouse), reacquires, and retries; on failure clears the state buffer (or clears m_gamepads[0].m_pDevice for joystick). Polls primary/secondary gamepads when m_nGamepadCount > 0 and g_pGameApp->m_pInputConfig->m_bUseGamepad != 0, resets disconnected primary index to -1, and returns whether the primary gamepad remains connected.
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /Ob2 /Oi /G7). Intrinsic memcpy/memset expand to rep movsd/rep stosd for 256-byte and 80-byte buffers and four unrolled dword moves for the 16-byte DMouseState, with the two mouse error paths keeping separate 4-dword zero blocks while keyboard error paths tail-merge.
 */

#include "je_common.h"
#include <string.h>

struct IDirectInputDevice8 {
    virtual int __stdcall VFunc00() = 0;
    virtual int __stdcall VFunc01() = 0;
    virtual int __stdcall VFunc02() = 0;
    virtual int __stdcall VFunc03() = 0;
    virtual int __stdcall VFunc04() = 0;
    virtual int __stdcall VFunc05() = 0;
    virtual int __stdcall VFunc06() = 0;
    virtual int __stdcall Acquire() = 0;                                             // +0x1c
    virtual int __stdcall VFunc08() = 0;
    virtual int __stdcall GetDeviceState(unsigned int cbData, void* lpvData) = 0;    // +0x24
    virtual int __stdcall VFunc10() = 0;
    virtual int __stdcall VFunc11() = 0;
    virtual int __stdcall VFunc12() = 0;
    virtual int __stdcall SetCooperativeLevel(void* hwnd, unsigned int dwFlags) = 0; // +0x34
    virtual int __stdcall VFunc14() = 0;
    virtual int __stdcall VFunc15() = 0;
    virtual int __stdcall VFunc16() = 0;
    virtual int __stdcall VFunc17() = 0;
    virtual int __stdcall VFunc18() = 0;
    virtual int __stdcall VFunc19() = 0;
    virtual int __stdcall VFunc20() = 0;
    virtual int __stdcall VFunc21() = 0;
    virtual int __stdcall VFunc22() = 0;
    virtual int __stdcall VFunc23() = 0;
    virtual int __stdcall VFunc24() = 0;
    virtual int __stdcall Poll() = 0;                                                // +0x64
};

struct DMouseState {
    int lX;
    int lY;
    int lZ;
    unsigned char rgbButtons[4];
};

struct CGamepadDevice {
    unsigned char m_pad0000[0x32f8];
    int m_bConnected;                 // +0x32f8
    unsigned char m_pad32fc[0x0c];
    IDirectInputDevice8* m_pDevice;   // +0x3308
    unsigned char m_pad330c[0x9c];    // total = 0x33a8

    void Poll();
};

struct CInputConfig {
    unsigned char m_pad00[0xcc];
    int m_bUseGamepad;                // +0xcc
};

struct CGameApp {
    unsigned char m_pad00[0xb8];
    CInputConfig* m_pInputConfig;     // +0xb8
};

extern float g_fFrameRate;
extern int g_bInputActive;
extern void* g_hMainWnd;
extern CGameApp* g_pGameApp;

struct CInputManager {
    unsigned char m_keyState[0x100];      // +0x000
    unsigned char m_prevKeyState[0x100];  // +0x100
    DMouseState m_prevMouseState;         // +0x200
    DMouseState m_mouseState;             // +0x210
    unsigned char m_pad220[0x24c];
    unsigned char m_joyState[0x50];       // +0x46c
    unsigned char m_pad4bc[0x8];
    IDirectInputDevice8* m_pKeyboard;     // +0x4c4
    IDirectInputDevice8* m_pMouse;        // +0x4c8
    IDirectInputDevice8* m_pJoystick;     // +0x4cc
    CGamepadDevice m_gamepads[4];         // +0x4d0..+0xd36f
    int m_nPrimaryPadIdx;                 // +0xd370
    int m_nSecondaryPadIdx;               // +0xd374
    int m_padD378;                        // +0xd378
    int m_nGamepadCount;                  // +0xd37c
    unsigned char m_padD380[0x1724];
    int m_nPollCount;                     // +0xeaa4
    float m_fElapsedTime;                 // +0xeaa8

    int PollDevices();
};

int CInputManager::PollDevices() {
    if (g_fFrameRate == 0.0f) {
        g_fFrameRate = 0.000001f;
    }

    m_fElapsedTime = (float)(m_nPollCount++) / g_fFrameRate;
    memcpy(m_prevKeyState, m_keyState, sizeof(m_keyState));

    if (m_pKeyboard != 0) {
        m_pKeyboard->Poll();
        memset(m_keyState, 0, sizeof(m_keyState));
        if (g_bInputActive != 0) {
            int hr = m_pKeyboard->GetDeviceState(sizeof(m_keyState), m_keyState);
            if ((hr == (int)0x8007001e || hr == (int)0x8007000c) && g_hMainWnd != 0) {
                m_pKeyboard->SetCooperativeLevel(g_hMainWnd, 5);
                if (m_pKeyboard->Acquire() >= 0) {
                    m_pKeyboard->Poll();
                    if (m_pKeyboard->GetDeviceState(sizeof(m_keyState), m_keyState) < 0) {
                        memset(m_keyState, 0, sizeof(m_keyState));
                    }
                } else {
                    memset(m_keyState, 0, sizeof(m_keyState));
                }
            }
        }
    }

    if (m_pMouse != 0) {
        m_pMouse->Poll();
        m_prevMouseState = m_mouseState;
        if (g_bInputActive == 0) {
            memset(&m_mouseState, 0, sizeof(m_mouseState));
        } else {
            int hr = m_pMouse->GetDeviceState(sizeof(m_mouseState), &m_mouseState);
            if ((hr == (int)0x8007001e || hr == (int)0x8007000c) && g_hMainWnd != 0) {
                m_pMouse->SetCooperativeLevel(g_hMainWnd, 6);
                if (m_pMouse->Acquire() >= 0) {
                    m_pMouse->Poll();
                    if (m_pMouse->GetDeviceState(sizeof(m_mouseState), &m_mouseState) < 0) {
                        memset(&m_mouseState, 0, sizeof(m_mouseState));
                    }
                } else {
                    memset(&m_mouseState, 0, sizeof(m_mouseState));
                }
            }
        }
    }

    if (m_pJoystick != 0) {
        m_pJoystick->Poll();
        memset(m_joyState, 0, sizeof(m_joyState));
        if (g_bInputActive != 0) {
            int hr = m_pJoystick->GetDeviceState(sizeof(m_joyState), m_joyState);
            if ((hr == (int)0x8007001e || hr == (int)0x8007000c) && g_hMainWnd != 0) {
                m_pJoystick->SetCooperativeLevel(g_hMainWnd, 5);
                hr = m_pJoystick->Acquire();
                if (hr >= 0) {
                    m_pJoystick->Poll();
                    hr = m_pJoystick->GetDeviceState(sizeof(m_joyState), m_joyState);
                }
            }
            if (hr < 0) {
                m_gamepads[0].m_pDevice = 0;
            } else {
                m_gamepads[0].m_pDevice = m_pJoystick;
            }
        }
    }

    if (m_nGamepadCount > 0) {
        if (m_nPrimaryPadIdx != -1 && g_pGameApp->m_pInputConfig->m_bUseGamepad != 0) {
            m_gamepads[m_nPrimaryPadIdx].Poll();
        }
        if (m_nSecondaryPadIdx != -1 && g_pGameApp->m_pInputConfig->m_bUseGamepad != 0) {
            m_gamepads[m_nSecondaryPadIdx].Poll();
        }
    }

    if (m_nPrimaryPadIdx != -1 && m_gamepads[m_nPrimaryPadIdx].m_bConnected == 0) {
        m_nPrimaryPadIdx = -1;
    }

    if (m_nGamepadCount > 0 && m_nPrimaryPadIdx != -1 && m_gamepads[m_nPrimaryPadIdx].m_bConnected != 0) {
        return 1;
    }
    return 0;
}
