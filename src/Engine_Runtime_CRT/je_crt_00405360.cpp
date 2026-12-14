// Function: je_crt_00405360
// Address:  0x00405360 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:36:51.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405360
/*
 * Notes:
 * CAnimationContainer::GetAnimationBlendTime(int nAnimationIndex, CObjectCreature* pCreature) is a floating-point property getter in Jade Empire's animation container (.\canimationcontainer.cpp, "animations" table), matching the pattern of sibling getters GetAnimationPriority (0x00405160) and GetAnimationFlags (0x00405220).
 * 
 * Struct layout and parameters:
 * - this (ECX): CAnimationContainer instance.
 *   - +0x00 (CAnimationEntry* m_pEntries): contiguous array of 0x50-byte (80-byte) animation metadata records.
 *   - +0x04 (int m_nNumEntries): total number of loaded animation entries.
 * - CAnimationEntry (0x50 bytes):
 *   - +0x48 (float m_fBlendTime): 32-bit IEEE float parameter returned on the x87 FPU stack (ST(0)).
 *   - +0x4c (int m_nFlags): final 32-bit field of each entry.
 * - nAnimationIndex ([esp+0x4]): base animation index to look up.
 * - pCreature ([esp+0x8]): optional CObjectCreature pointer passed to ResolveAnimationIndex (0x00405020) for creature-specific override resolution.
 * 
 * Algorithm and edge cases:
 * Calls ResolveAnimationIndex(nAnimationIndex, pCreature). If 0 <= nResolved < m_nNumEntries, loads and returns m_pEntries[nResolved].m_fBlendTime; otherwise falls back to m_pEntries[0].m_fBlendTime.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) scales the 0x50-byte record stride via lea edx, [eax+eax*4] and shl edx, 4, then emits fld DWORD PTR [edx+eax+0x48] (in-range) or fld DWORD PTR [ecx+0x48] (fallback) before separate pop esi; ret 8 epilogues.
 */

#include "je_common.h"

class CObjectCreature;

struct CAnimationEntry {
    uint8_t m_pad00[0x48];
    float m_fBlendTime;     // +0x48
    int m_nFlags;           // +0x4c (total size = 0x50 bytes)
};

class CAnimationContainer {
public:
    CAnimationEntry* m_pEntries; // +0x00
    int m_nNumEntries;           // +0x04

    int ResolveAnimationIndex(int nAnimationIndex, CObjectCreature* pCreature);
    float GetAnimationBlendTime(int nAnimationIndex, CObjectCreature* pCreature);
};

float CAnimationContainer::GetAnimationBlendTime(int nAnimationIndex, CObjectCreature* pCreature) {
    int nResolved = ResolveAnimationIndex(nAnimationIndex, pCreature);
    if (nResolved >= 0 && nResolved < m_nNumEntries) {
        return m_pEntries[nResolved].m_fBlendTime;
    }
    return m_pEntries[0].m_fBlendTime;
}
