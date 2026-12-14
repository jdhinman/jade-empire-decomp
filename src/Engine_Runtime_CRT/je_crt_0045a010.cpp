// Function: je_crt_0045a010
// Address:  0x0045a010 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:39.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a010
/*
 * Notes:
 * Role & Subsystem: Flag-clearing mutator on an Aurora runtime registry/container (modeled as CStatusRegistry::ClearEntryBit1 in Engine_Runtime_CRT.cpp) that looks up an entry by 32-bit ID and clears bit 1 (0x02) of its flags byte at offset +0x38.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX forwarded to FindEntry, 1 stack argument nId at [esp+0x4]; returns int boolean 1 on success or 0 if not found; callee cleans 4 bytes via ret 0x4).
 * - Callee: CStatusRegistry::FindEntry(uint32_t) at 0x00459f80 (__thiscall, returns CStatusEntry* in EAX).
 * - CStatusEntry::m_nFlags at offset +0x38 (uint8_t).
 * 
 * Algorithm & Side Effects:
 * 1. Forwards this and nId to FindEntry(nId) at 0x00459f80.
 * 2. If FindEntry returns null, returns 0 immediately.
 * 3. Otherwise clears bit 1 of pEntry->m_nFlags via &= ~0x02 (and BYTE PTR [eax+0x38], 0xfd) and returns 1.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Safely handles missing IDs without dereferencing null.
 * - MSVC 7.1 (/O2) reuses EAX=0 on the null path (returning directly via ret 0x4) and emits a single-byte memory AND with 0xFD on the non-null path, requiring zero stack frame and zero callee-saved registers.
 */

#include "je_common.h"

struct CStatusEntry {
    unsigned char m_pad00[0x38];
    unsigned char m_nFlags;
};

class CStatusRegistry {
public:
    CStatusEntry* FindEntry(uint32_t nId);
    int ClearEntryBit1(uint32_t nId);
};

int CStatusRegistry::ClearEntryBit1(uint32_t nId) {
    CStatusEntry* pEntry = FindEntry(nId);
    if (!pEntry) {
        return 0;
    }
    pEntry->m_nFlags &= ~0x02;
    return 1;
}
