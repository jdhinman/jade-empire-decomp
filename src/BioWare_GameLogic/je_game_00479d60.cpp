// Function: je_game_00479d60
// Address:  0x00479d60 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:42.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479d60
/*
 * Notes:
 * Role & Subsystem: Null-safe signed integer getter on a BioWare Aurora game entity (modeled as CGameEntity::GetFactionId in BioWare_GameLogic.cpp), sibling of 0x00479bc0, retrieving a 32-bit field at offset +0x5C from the entity's virtual component at vtable +0x7C and returning -1 if absent.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, returns int in EAX).
 * - CGameEntity vtable +0x7C (slot 31): GetStatsComponent() returning CCreatureStats* (or null).
 * - CCreatureStats::m_nFactionId at offset +0x5C (4 B).
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual GetStatsComponent() (vtable +0x7C).
 * 2. If non-null, calls GetStatsComponent() a second time and returns [eax+0x5C].
 * 3. If null, returns -1 (0xFFFFFFFF).
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Uncached virtual accessor emits two virtual dispatches through vtable +0x7C.
 * - MSVC 7.1 (/O2) preserves ESI across both virtual calls and encodes the fallback -1 return as or eax, 0xffffffff (3 bytes) on the null branch.
 */

#include "je_common.h"

class CCreatureStats {
public:
    unsigned char m_pad00[0x5C];
    int m_nFactionId;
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

    int GetFactionId();
};

int CGameEntity::GetFactionId() {
    if (GetStatsComponent()) {
        return GetStatsComponent()->m_nFactionId;
    }
    return -1;
}
