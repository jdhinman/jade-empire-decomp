// Function: je_crt_00405160
// Address:  0x00405160 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:35:00.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405160
/*
 * Notes:
 * CAnimationContainer::GetAnimationPriority(int nAnimationIndex, CObjectCreature* pCreature) is a lookup method in Jade Empire's animation container (source path .\canimationcontainer.cpp, table "animations").
 * 
 * Struct layout and parameters:
 * - this (ECX): CAnimationContainer instance.
 *   - +0x00 (CAnimationEntry* m_pEntries): contiguous array of 0x50-byte (80-byte) animation metadata records.
 *   - +0x04 (int m_nNumEntries): total number of loaded animation entries.
 * - CAnimationEntry (0x50 bytes):
 *   - +0x14 / +0x18: alternate/override animation indices consulted recursively by ResolveAnimationIndex (0x00405020) when creature state flags apply.
 *   - +0x1c (int m_nPriority): 32-bit integer property returned by this getter.
 * - nAnimationIndex ([esp+0x4]): requested base animation index.
 * - pCreature ([esp+0x8]): optional CObjectCreature pointer used to resolve creature-specific animation overrides.
 * 
 * Algorithm and edge cases:
 * Calls ResolveAnimationIndex(nAnimationIndex, pCreature). If the resolved index satisfies 0 <= nResolved < m_nNumEntries, returns m_pEntries[nResolved].m_nPriority. Otherwise falls back to the default entry m_pEntries[0].m_nPriority (assuming m_pEntries is non-null).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) computes the 0x50-byte element stride via lea edx, [eax+eax*4] followed by shl edx, 4 and indexes [edx+eax+0x1c], emitting two separate pop esi; ret 8 epilogues for the in-range and fallback branches.
 */

#include "je_common.h"

class CObjectCreature;

struct CAnimationEntry {
    uint8_t m_pad00[0x1c];
    int m_nPriority;        // +0x1c
    uint8_t m_pad20[0x30];  // total size = 0x50 bytes
};

class CAnimationContainer {
public:
    CAnimationEntry* m_pEntries; // +0x00
    int m_nNumEntries;           // +0x04

    int ResolveAnimationIndex(int nAnimationIndex, CObjectCreature* pCreature);
    int GetAnimationPriority(int nAnimationIndex, CObjectCreature* pCreature);
};

int CAnimationContainer::GetAnimationPriority(int nAnimationIndex, CObjectCreature* pCreature) {
    int nResolved = ResolveAnimationIndex(nAnimationIndex, pCreature);
    if (nResolved >= 0 && nResolved < m_nNumEntries) {
        return m_pEntries[nResolved].m_nPriority;
    }
    return m_pEntries[0].m_nPriority;
}
