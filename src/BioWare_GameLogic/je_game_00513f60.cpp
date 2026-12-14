// Function: je_game_00513f60
// Address:  0x00513f60 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:08:54.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513f60
/*
 * Notes:
 * CGuiControl::SetCustomState (0x00513f60, 50 bytes, BioWare_GameLogic.cpp) updates two packed state bitfields on a GUI control object and invalidates its cached overlay sub-object.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CGuiControl` instance.
 *   - `+0x48` (32-bit bitfield word):
 *     - Bits 0..5: `m_nFlagsLow` (6 bits, preserved).
 *     - Bit 6 (mask `0x40`): `m_bCustomState` (1 bit, updated from `bState`).
 *     - Bits 7..8 (mask `0x180`): `m_nDisplayMode` (2 bits, updated from global `g_nDefaultDisplayMode`).
 * - `bState` ([esp+0x4]): Integer flag whose least-significant bit is written into bit 6 of `+0x48`.
 * - Global `g_nDefaultDisplayMode` (`0x006f6a62`, `uint8_t`): Global 8-bit display mode value whose low 2 bits are copied into bits 7..8 of `+0x48`.
 * 
 * Algorithm & Side Effects:
 * 1. Inserts bit 0 of `bState` into bit 6 of `[this + 0x48]`.
 * 2. Zero-extends the global byte at `0x006f6a62` and inserts its low 2 bits into bits 7..8 of `[this + 0x48]`.
 * 3. Invokes `this->ClearCachedOverlay()` (`0x0051bcd0`), which deletes any cached overlay object stored at `[this + 0xc4]` via its virtual destructor and resets the pointer to null.
 * 
 * Edge Cases & Codegen:
 * Only the low bit of `bState` and low two bits of `g_nDefaultDisplayMode` affect the bitfield word. MSVC 7.1 `/O2` emits its canonical XOR-AND-XOR bitfield insertion sequences for both fields (reloading `[ecx+0x48]` for the second update) followed by `call 0x51bcd0; ret 0x4`, matching all 14 instructions and 50 bytes.
 */

#include "je_common.h"

extern uint8_t g_nDefaultDisplayMode;

class CGuiControl {
public:
    uint8_t  m_pad00[0x48];
    uint32_t m_nFlagsLow : 6;
    uint32_t m_bCustomState : 1;
    uint32_t m_nDisplayMode : 2;
    uint32_t m_nFlagsHigh : 23;

    void ClearCachedOverlay();
    void SetCustomState(int bState);
};

void CGuiControl::SetCustomState(int bState) {
    m_bCustomState = bState;
    m_nDisplayMode = g_nDefaultDisplayMode;
    ClearCachedOverlay();
}
