// Function: je_game_00423740
// Address:  0x00423740 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:58:14.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423740
/*
 * Notes:
 * BioWare_GameLogic.cpp, sub_00423740 - a packed bitfield setter for Jade Empire's game-logic layer. ABI: __thiscall, this in ECX pointing at a 32-bit field at offset 0, one uint32 stack argument, callee pops it (ret 0x4). Behaviour: if the field still holds an external sentinel value it is reset to 0; then the field's own bits select one of two layouts - when field & select-mask is non-zero the incoming value is written through maskA/shiftA, otherwise through maskB/shiftB. Each write clears the selected bits with an AND-NOT store, then shifts the argument by the external shift count, masks it and ORs it in with a second store, so existing neighbouring bits survive. For modders this is the canonical VC7.1 idiom for Jade Empire flag words: keep the masks and shifts as extern globals so cl emits ds: memory operands, write the read-modify-write as two statements to reproduce the double store, and keep the field value in ECX so it can die before the shift count clobbers it.
 */

#include "je_common.h"

extern uint32_t g_je_423740_sentinel;
extern uint32_t g_je_423740_selmask;
extern uint32_t g_je_423740_maskA;
extern uint32_t g_je_423740_shiftA;
extern uint32_t g_je_423740_maskB;
extern uint32_t g_je_423740_shiftB;

class CGameLogicField {
public:
    uint32_t m_nBits;
    void SetPacked(uint32_t value);
};

void CGameLogicField::SetPacked(uint32_t value) {
    if (m_nBits == g_je_423740_sentinel) {
        m_nBits = 0;
    }
    if (m_nBits & g_je_423740_selmask) {
        m_nBits &= ~g_je_423740_maskA;
        m_nBits |= (value << g_je_423740_shiftA) & g_je_423740_maskA;
    } else {
        m_nBits &= ~g_je_423740_maskB;
        m_nBits |= (value << g_je_423740_shiftB) & g_je_423740_maskB;
    }
}
