// Function: je_crt_00405220
// Address:  0x00405220 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:36:08.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405220
/*
 * Notes:
 * CAnimationContainer::GetAnimationFlags(int nAnimationIndex, CObjectCreature* pCreature) is a property lookup method in Jade Empire's animation container (.\canimationcontainer.cpp, "animations" table), sharing the exact structure of sibling getter GetAnimationPriority (0x00405160).
 * 
 * Struct layout and parameters:
 * - this (ECX): CAnimationContainer instance.
 *   - +0x00 (CAnimationEntry* m_pEntries): contiguous array of 0x50-byte (80-byte) animation metadata records.
 *   - +0x04 (int m_nNumEntries): total number of entries in the animation table.
 * - CAnimationEntry (0x50 bytes):
 *   - +0x4c (int m_nFlags): final 32-bit integer field of each animation record, returned by this method.
 * - nAnimationIndex ([esp+0x4]): base animation index requested by the caller (e.g. 0x004c8980).
 * - pCreature ([esp+0x8]): optional CObjectCreature pointer used by ResolveAnimationIndex (0x00405020) to apply creature-specific override indices.
 * 
 * Algorithm and edge cases:
 * Calls ResolveAnimationIndex(nAnimationIndex, pCreature). When the resolved index satisfies 0 <= nResolved < m_nNumEntries, returns m_pEntries[nResolved].m_nFlags; otherwise falls back to the default entry m_pEntries[0].m_nFlags.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) scales the 0x50-byte stride with lea edx, [eax+eax*4] and shl edx, 4, reading [edx+eax+0x4c], with separate pop esi; ret 8 epilogues for the valid-index and fallback paths.
 */

#include "je_common.h"

class CObjectCreature;

struct CAnimationEntry {
    uint8_t m_pad00[0x4c];
    int m_nFlags;           // +0x4c (last field of 0x50-byte record)
};

class CAnimationContainer {
public:
    CAnimationEntry* m_pEntries; // +0x00
    int m_nNumEntries;           // +0x04

    int ResolveAnimationIndex(int nAnimationIndex, CObjectCreature* pCreature);
    int GetAnimationFlags(int nAnimationIndex, CObjectCreature* pCreature);
};

int CAnimationContainer::GetAnimationFlags(int nAnimationIndex, CObjectCreature* pCreature) {
    int nResolved = ResolveAnimationIndex(nAnimationIndex, pCreature);
    if (nResolved >= 0 && nResolved < m_nNumEntries) {
        return m_pEntries[nResolved].m_nFlags;
    }
    return m_pEntries[0].m_nFlags;
}
