// Function: je_game_00423b00
// Address:  0x00423b00 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:18.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423b00
/*
 * Notes:
 * BioWare Aurora Engine object flag mutator `CGameAreaObject::SetVisibilityBit(int bVisible)` (21 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Sets or clears bit 5 (`0x20`) in the compact state-flags byte stored at offset `+0x0A` on a game/area object record.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGameAreaObject*` instance.
 *   - `+0x0A`: `unsigned char m_nStateFlags` — packed object status flags byte (bit 5 = `0x20`, inverse mask = `0xDF`).
 * - `bVisible` (`[esp+0x4]`): Non-zero to set bit `0x20`, zero to clear it.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `bVisible == 0` via `cmp DWORD PTR [esp+0x4], 0; je`.
 * 2. If non-zero, executes `or BYTE PTR [ecx+0xA], 0x20` and returns (`ret 0x4`).
 * 3. If zero, executes `and BYTE PTR [ecx+0xA], 0xDF` and returns (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits direct memory-immediate `or`/`and` instructions with separate `ret 0x4` epilogues (6/6 instructions exact).
 */

class CGameAreaObject
{
public:
    unsigned char m_pad00[0xA];
    unsigned char m_nStateFlags;
    void SetVisibilityBit(int bVisible);
};
void CGameAreaObject::SetVisibilityBit(int bVisible)
{
    if (bVisible != 0)
    {
        m_nStateFlags |= 0x20;
    }
    else
    {
        m_nStateFlags &= ~0x20;
    }
}
