// Function: je_render_00594760
// Address:  0x00594760 (615 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:43.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594760
/*
 * Notes:
 * Purpose: Polls DirectInput keyboard, mouse (DIMOUSESTATE), and gamepad (DIJOYSTATE) input buffers to auto-detect whether the player is actively using keyboard/mouse (0) or a gamepad/controller (1), updating and returning the active input mode flag at offset 0x324.
 * 
 * Struct layout & offsets (this in ECX, __thiscall, 0 stack args):
 * - 0x324 (int m_bUsingGamepad): Current input mode flag (0 = keyboard/mouse, 1 = gamepad).
 * - 0x328 (uint8_t m_keyStatePrev[256]): Previous 256-key DirectInput keyboard state array.
 * - 0x428 (uint8_t m_keyStateCurr[256]): Current 256-key DirectInput keyboard state array (checked before 0x328).
 * - 0x528 / 0x538 (MouseState m_mousePrev / m_mouseCurr, 16 bytes each): DIMOUSESTATE layout (lX at +0x00, lY at +0x04, lZ at +0x08, rgbButtons[4] at +0x0C). Mouse X/Y movement uses a deadzone of > 5; scroll wheel (lZ) and all 4 buttons trigger on any nonzero value.
 * - 0x548 / 0x598 (JoyState m_joyPrev / m_joyCurr, 80 bytes each): DIJOYSTATE layout (lX/lY/lZ at +0x00..+0x08, lRx/lRy/lRz at +0x0C..+0x14, rglSlider[2] at +0x18, rgdwPOV[4] at +0x20, rgbButtons[32] at +0x30). All 6 analog axes use a deadzone threshold of > 0x4000 (16384), checked in order lRx, lRy, lRz, lX, lY, lZ. POV hats are tested via their low 16 bits ((uint16_t)rgdwPOV[i] != 0xFFFF, matching DirectInput LOWORD centered-hat convention).
 * - 0x5E8 (int m_bCheckKeyboardMouse): Guard flag enabling keyboard/mouse activity scanning.
 * - 0x5EC (int m_bCheckGamepad): Guard flag enabling gamepad activity scanning.
 * 
 * ABI & codegen rationale (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy):
 * - Intrinsic abs() from <stdlib.h> is required to emit the branchless cdq/xor/sub sequence; a manual ternary emits cmp/jge/neg.
 * - Casting rgdwPOV[i] to uint16_t emits `mov esi, 0xFFFF; cmp WORD PTR [edx-0x48], si`, whereas masking with & 0xFFFF emits 32-bit loads and `and` instructions.
 * - Keeping the three early-return `if` blocks separate inside the 32-iteration joystick loop gives MSVC enough uses of constant 1 to hoist `1` into EDI (`mov edi, 0x1`) and emit `add eax, edi` in both loops, matching all 179 instructions identically.
 * 
 * Edge cases & modding notes:
 * - Early returns on keyboard key presses or joystick slider/POV/button activity intentionally skip clearing m_bCheckKeyboardMouse (0x5E8) and m_bCheckGamepad (0x5EC), whereas mouse movement/clicks set m_bUsingGamepad = 0 and fall through to still check the gamepad (allowing gamepad input to override mouse jitter in the same tick) before clearing both dirty flags at the function epilogue.
 * - Mods wanting to adjust mouse sensitivity or stick deadzone for auto-switching can patch the immediate thresholds 5 (mouse lX/lY) and 0x4000 (gamepad axes).
 */

#include "je_common.h"
#include <stdlib.h>

struct DirectInputMouseState {
    int32_t lX;
    int32_t lY;
    int32_t lZ;
    uint8_t rgbButtons[4];
};

struct DirectInputJoyState {
    int32_t lX;
    int32_t lY;
    int32_t lZ;
    int32_t lRx;
    int32_t lRy;
    int32_t lRz;
    int32_t rglSlider[2];
    uint32_t rgdwPOV[4];
    uint8_t rgbButtons[32];
};

struct InputDeviceState {
    uint8_t pad_000[0x324];
    int32_t m_bUsingGamepad;
    uint8_t m_prevKeyState[256];
    uint8_t m_currKeyState[256];
    DirectInputMouseState m_currMouseState;
    DirectInputMouseState m_prevMouseState;
    DirectInputJoyState m_currJoyState;
    DirectInputJoyState m_prevJoyState;
    int32_t m_bKeyboardMouseUpdated;
    int32_t m_bGamepadUpdated;

    int32_t sub_00594760();
};

int32_t InputDeviceState::sub_00594760() {
    if (m_bKeyboardMouseUpdated) {
        for (int i = 0; i < 256; ++i) {
            if (m_currKeyState[i] || m_prevKeyState[i]) {
                m_bUsingGamepad = 0;
                return 0;
            }
        }
        if (abs(m_currMouseState.lX) > 5 || abs(m_prevMouseState.lX) > 5 ||
            abs(m_currMouseState.lY) > 5 || abs(m_prevMouseState.lY) > 5 ||
            m_currMouseState.lZ != 0 || m_prevMouseState.lZ != 0 ||
            m_currMouseState.rgbButtons[0] || m_prevMouseState.rgbButtons[0] ||
            m_currMouseState.rgbButtons[1] || m_prevMouseState.rgbButtons[1] ||
            m_currMouseState.rgbButtons[2] || m_prevMouseState.rgbButtons[2] ||
            m_currMouseState.rgbButtons[3] || m_prevMouseState.rgbButtons[3]) {
            m_bUsingGamepad = 0;
        }
    }
    if (m_bGamepadUpdated) {
        if (abs(m_currJoyState.lRx) > 0x4000 || abs(m_prevJoyState.lRx) > 0x4000 ||
            abs(m_currJoyState.lRy) > 0x4000 || abs(m_prevJoyState.lRy) > 0x4000 ||
            abs(m_currJoyState.lRz) > 0x4000 || abs(m_prevJoyState.lRz) > 0x4000 ||
            abs(m_currJoyState.lX) > 0x4000 || abs(m_prevJoyState.lX) > 0x4000 ||
            abs(m_currJoyState.lY) > 0x4000 || abs(m_prevJoyState.lY) > 0x4000 ||
            abs(m_currJoyState.lZ) > 0x4000 || abs(m_prevJoyState.lZ) > 0x4000) {
            m_bUsingGamepad = 1;
        } else {
            for (int i = 0; i < 32; ++i) {
                if (i < 2) {
                    if (m_currJoyState.rglSlider[i] || m_prevJoyState.rglSlider[i]) {
                        m_bUsingGamepad = 1;
                        return 1;
                    }
                }
                if (i < 4) {
                    if ((uint16_t)m_currJoyState.rgdwPOV[i] != 0xFFFF ||
                        (uint16_t)m_prevJoyState.rgdwPOV[i] != 0xFFFF) {
                        m_bUsingGamepad = 1;
                        return 1;
                    }
                }
                if (m_currJoyState.rgbButtons[i] || m_prevJoyState.rgbButtons[i]) {
                    m_bUsingGamepad = 1;
                    return 1;
                }
            }
        }
    }
    m_bKeyboardMouseUpdated = 0;
    m_bGamepadUpdated = 0;
    return m_bUsingGamepad;
}
