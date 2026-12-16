// Function: je_render_005946b0
// Address:  0x005946b0 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:35:28.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005946b0
/*
 * Notes:
 * Subsystem & Purpose: CInputStateBuffer::UpdateJoystickState (sub_005946b0, VA 0x005946b0, 85 bytes) in Aurora_Renderer_D3D9.cpp is the PC DirectInput gamepad state-update method paired with keyboard (0x00594670) and mouse (0x00594710) state pushers, feeding the auto-switching input detector at 0x00594760 and invoked from the input/gameplay poll loop at je_game_006678e0. When the global Z-axis-to-trigger mapping toggle (g_bMapJoystickZAxisToButtons) is non-zero, it synthesizes DirectInput digital button presses (0x80 high-bit pressed state) from the combined Xbox-style analog Z trigger axis: lZ > 100 sets rgbButtons[10] (+0x3A) and lZ < -100 sets rgbButtons[11] (+0x3B), mutating the caller-supplied DIJOYSTATE buffer in place. Unconditionally afterward, it flags the gamepad dirty indicator at +0x5EC, archives the 80-byte current DIJOYSTATE (+0x548) into the previous-frame slot (+0x598), and copies the incoming 80-byte DIJOYSTATE into +0x548.
 * 
 * Calling Convention & Register Mapping: __thiscall member function (this in ECX, 1 stack parameter pNewState at [esp+0x4], callee cleans 4 bytes via ret 0x4, void return). EDX holds pNewState, EAX holds pNewState->m_lZ during the threshold check and later caches &m_currJoyState ([ecx+0x548]), while ESI and EDI are saved around the two 20-dword (80-byte) rep movsd block copies.
 * 
 * Struct Layout & Offsets: SDiJoyState matches DirectInput DIJOYSTATE (0x50 = 80 bytes: lX/lY/lZ at +0x00/+0x04/+0x08, lRx/lRy/lRz at +0x0C..+0x14, rglSlider[2] at +0x18, rgdwPOV[4] at +0x20, rgbButtons[32] at +0x30 so buttons 10 and 11 lie at +0x3A and +0x3B). CInputStateBuffer holds m_currJoyState at +0x548, m_prevJoyState at +0x598, and int32_t m_bJoyStateUpdated at +0x5EC.
 * 
 * Edge Cases & Modding Notes: No null check is performed on pNewState. Because rgbButtons[10]/[11] are only set (never cleared) when exceeding +/-100, neutral Z values in [-100, 100] preserve any hardware button state already in those slots. Mods remapping modern XInput/DirectInput triggers can adjust the +/-100 deadzone immediates (0x64 / 0xFFFFFF9C) or toggle g_bMapJoystickZAxisToButtons.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, keeping m_bJoyStateUpdated = 1 and both POD struct assignments outside the g_bMapJoystickZAxisToButtons guard makes pNewState live on both sides of the entry branch (je targets push esi, not ret 0x4). Consequently, C2 hoists mov edx, [esp+0x4] between cmp BYTE PTR ds:<addr>, 0 and je, lowers both 80-byte POD assignments to mov ecx, 0x14; rep movsd reusing EAX (&m_currJoyState) first as ESI then as EDI, and produces a 26/26 instruction, 100% byte-identical match.
 */

#include "je_common.h"

extern uint8_t g_bMapJoystickZAxisToButtons;

struct SDiJoyState {
    int32_t m_lX;
    int32_t m_lY;
    int32_t m_lZ;
    int32_t m_lRx;
    int32_t m_lRy;
    int32_t m_lRz;
    int32_t m_rglSlider[2];
    uint32_t m_rgdwPOV[4];
    uint8_t m_rgbButtons[32];
};

class CInputStateBuffer {
public:
    uint8_t m_pad00[0x548];
    SDiJoyState m_currJoyState;
    SDiJoyState m_prevJoyState;
    uint8_t m_pad5E8[0x4];
    int32_t m_bJoyStateUpdated;

    void UpdateJoystickState(SDiJoyState* pNewState);
};

void CInputStateBuffer::UpdateJoystickState(SDiJoyState* pNewState) {
    if (g_bMapJoystickZAxisToButtons != 0) {
        if (pNewState->m_lZ > 100) {
            pNewState->m_rgbButtons[10] = 0x80;
        } else if (pNewState->m_lZ < -100) {
            pNewState->m_rgbButtons[11] = 0x80;
        }
    }
    m_bJoyStateUpdated = 1;
    m_prevJoyState = m_currJoyState;
    m_currJoyState = *pNewState;
}
