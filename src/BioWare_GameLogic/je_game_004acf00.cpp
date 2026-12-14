// Function: je_game_004acf00
// Address:  0x004acf00 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:28:21.640Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acf00
/*
 * Notes:
 * CGameEntityObject::InitializeState (BioWare_GameLogic.cpp) initializes or resets a derived Aurora game entity's runtime fields after delegating base object initialization to CGameObjectBase::InitializeBaseState.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CGameEntityObject instance deriving from CGameObjectBase (whose base initialization clears flags at +0x04, resets object ID at +0x08 to OBJECT_INVALID, and allocates a 16-byte helper block at +0x34).
 * - Derived fields modified by this method:
 *   - m_nActiveFlags (uint32_t) at +0x218
 *   - m_nInteractionState (uint32_t) at +0x228
 *   - m_nEffectTimer (uint32_t) at +0x244
 *   - m_nSubState (uint32_t) at +0x250
 *   - m_wTargetSlot (uint16_t) at +0x254
 * 
 * Algorithm and side effects:
 * - Preserves this in ESI and calls CGameObjectBase::InitializeBaseState().
 * - Zeroes four 32-bit state fields in the exact source order +0x228, +0x244, +0x218, +0x250, then sets the 16-bit slot index at +0x254 to the invalid sentinel 0xFFFF.
 * - Returns void (does not touch vtable pointers or return this).
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oy), the compiler caches 0 in EAX via "xor eax, eax" and emits four consecutive DWORD stores followed by "mov WORD PTR [esi+0x254], 0xffff", matching all 11 instructions exactly.
 */

#include "je_common.h"

class CGameObjectBase {
public:
    void InitializeBaseState();
};

class CGameEntityObject : public CGameObjectBase {
public:
    unsigned char m_pad0[0x218];
    uint32_t m_nActiveFlags;
    unsigned char m_pad21c[0xc];
    uint32_t m_nInteractionState;
    unsigned char m_pad22c[0x18];
    uint32_t m_nEffectTimer;
    unsigned char m_pad248[0x8];
    uint32_t m_nSubState;
    uint16_t m_wTargetSlot;

    void InitializeState();
};

void CGameEntityObject::InitializeState() {
    CGameObjectBase::InitializeBaseState();
    m_nInteractionState = 0;
    m_nEffectTimer = 0;
    m_nActiveFlags = 0;
    m_nSubState = 0;
    m_wTargetSlot = 0xffff;
}
