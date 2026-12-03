// Function: je_game_00460860
// Address:  0x00460860 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:16.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460860
/*
 * Notes:
 * Purpose: `sub_00460860` (88 bytes, `BioWare_GameLogic.cpp`) is a `__thiscall` member function on a game-logic/animation node class (`CGameLogicNode`) that invokes `je_anim_0045f200` (modeled here as `CAnimSlot::Clear()`) on nine embedded 24-byte (`0x18`) subobjects.
 * Struct Offsets: `m_slot00` at `+0x00`, `0x1c`-byte intermediate block at `+0x18..+0x33`, `m_slot34` at `+0x34`, `m_slot4c` at `+0x4c`, and six consecutive `0x18`-byte slots at `+0x64`, `+0x7c`, `+0x94`, `+0xac`, `+0xc4`, and `+0xdc` (spanning through `+0xf3`).
 * ABI & Codegen: Under MSVC .NET 2003 `/O2 /Oy /EHsc`, a `__thiscall` method taking one 4-byte stack argument preserves `this` in `esi` (`push esi; mov esi, ecx`), reuses `ecx` directly for the `+0x00` call, computes `lea ecx, [esi+offset]` for the remaining eight calls, and cleans the unused stack parameter via `ret 0x4`. No SEH frame (`fs:0x0`) is generated because no local objects with non-trivial destructors exist.
 * Edge Cases: Offset `+0x4c` is called before `+0x34` prior to the contiguous `+0x64..+0xdc` sequence, indicating explicit source-ordered member calls (rather than compiler-generated destruction or a loop). The single 4-byte parameter is ignored, consistent with an unused flag or overridden interface slot.
 */

#include "je_common.h"

struct CAnimSlot {
    uint8_t data[0x18];
    void Clear();
};

class CGameLogicNode {
public:
    CAnimSlot m_slot00;
    uint8_t   m_pad18[0x1c];
    CAnimSlot m_slot34;
    CAnimSlot m_slot4c;
    CAnimSlot m_slot64;
    CAnimSlot m_slot7c;
    CAnimSlot m_slot94;
    CAnimSlot m_slotac;
    CAnimSlot m_slotc4;
    CAnimSlot m_slotdc;

    void sub_00460860(int);
};

void CGameLogicNode::sub_00460860(int) {
    m_slot00.Clear();
    m_slot4c.Clear();
    m_slot34.Clear();
    m_slot64.Clear();
    m_slot7c.Clear();
    m_slot94.Clear();
    m_slotac.Clear();
    m_slotc4.Clear();
    m_slotdc.Clear();
}
