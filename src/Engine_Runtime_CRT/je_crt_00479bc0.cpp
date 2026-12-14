// Function: je_crt_00479bc0
// Address:  0x00479bc0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:40.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479bc0
/*
 * Notes:
 * Role & Subsystem: Null-safe property accessor on a BioWare Aurora game entity (modeled as CGameEntity::GetActiveStyleId in Engine_Runtime_CRT.cpp) that retrieves a 32-bit field at offset +0xA8 from the entity's virtual component at vtable +0x7C, returning 0 if the component is absent.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, returns uint32_t in EAX).
 * - CGameEntity vtable +0x7C (slot 31): GetStatsComponent() returning CCreatureStats* (or null).
 * - CCreatureStats::m_nActiveStyleId at offset +0xA8 (4 B).
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual GetStatsComponent() (vtable +0x7C); if null, returns 0.
 * 2. Otherwise invokes GetStatsComponent() again and reads [eax+0xA8] as the return value.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Because the source writes if (!GetStatsComponent()) return 0; return GetStatsComponent()->m_nActiveStyleId; without caching the pointer, MSVC 7.1 emits two virtual calls through vtable +0x7C.
 * - On the null path, EAX is already 0, so MSVC jumps straight to pop esi / ret without emitting xor eax, eax.
 */

#include "je_common.h"

class CCreatureStats {
public:
    unsigned char m_pad00[0xA8];
    uint32_t m_nActiveStyleId;
};

class CGameEntity {
public:
    virtual void VSlot00() = 0; virtual void VSlot01() = 0; virtual void VSlot02() = 0; virtual void VSlot03() = 0;
    virtual void VSlot04() = 0; virtual void VSlot05() = 0; virtual void VSlot06() = 0; virtual void VSlot07() = 0;
    virtual void VSlot08() = 0; virtual void VSlot09() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0; virtual void VSlot13() = 0; virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual void VSlot16() = 0; virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0;
    virtual void VSlot20() = 0; virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0;
    virtual void VSlot24() = 0; virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0;
    virtual void VSlot28() = 0; virtual void VSlot29() = 0; virtual void VSlot30() = 0;
    virtual CCreatureStats* GetStatsComponent() = 0;

    uint32_t GetActiveStyleId();
};

uint32_t CGameEntity::GetActiveStyleId() {
    if (!GetStatsComponent()) {
        return 0;
    }
    return GetStatsComponent()->m_nActiveStyleId;
}
