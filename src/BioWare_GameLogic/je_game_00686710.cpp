// Function: je_game_00686710
// Address:  0x00686710 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:21.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686710
/*
 * Notes:
 * Byte-field setter `CGameActor::SetEnabled(uint8_t bEnabled)` (`0x00686710`) in `BioWare_GameLogic.cpp`, storing a 1-byte boolean/state flag into the object at offset `+0xe4`.
 * 
 * ABI and layout: `__thiscall` member function taking `this` in `ecx` and a single 1-byte stack parameter (`uint8_t` / `bool`) at `[esp+0x4]`, cleaning 4 bytes of stack on return (`ret 0x4`). Writes directly to `m_bEnabled` at `[this+0xe4]` with no return value.
 * 
 * Algorithm and edge cases: Direct single-byte assignment with no validation, clamping, or side effects beyond updating `[this+0xe4]`. Assumes `this` is non-null.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, compiles to a minimal 3-instruction, 13-byte sequence (`mov al, BYTE PTR [esp+0x4]`, `mov BYTE PTR [ecx+0xe4], al`, `ret 0x4`) with no stack frame or callee-saved register usage.
 */

#include "je_common.h"

class CGameActor {
public:
    uint8_t m_pad0[0xe4];
    uint8_t m_bEnabled;

    void SetEnabled(uint8_t bEnabled);
};

void CGameActor::SetEnabled(uint8_t bEnabled) {
    m_bEnabled = bEnabled;
}
