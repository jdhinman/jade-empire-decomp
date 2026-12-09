// Function: je_crt_00643c50
// Address:  0x00643c50 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:01:47.177Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643c50
/*
 * Notes:
 * CBlendWeightPair::GetMaxWeightedScore looks up two byte-keyed blend entries in a global `std::map<int, SBlendEntry>` and returns the larger of their two scaled weight scores (or `0.0f` if either entry is missing).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CBlendWeightPair`: `unsigned char m_nFirstId` (`+0x1`), `unsigned char m_nSecondId` (`+0x2`), `float m_fFirstScale` (`+0x4`), and `float m_fSecondScale` (`+0x8`).
 * - Global `g_pBlendEntryMap` (`0x7ee660`) points to `std::map<int, SBlendEntry>` (with red-black tree `_Tree::find` at `0x643730` and sentinel `_Myhead` at `+0x4`).
 * - Each `SBlendEntry` (`value_type::second`, at node `+0x10`) stores `unsigned char m_nWeight` at `+0x8`.
 * 
 * Algorithm & Side Effects:
 * - Caches `pMap = g_pBlendEntryMap` and looks up `m_nSecondId` and `m_nFirstId` via `pMap->find((int)nId)`, checking `it != pMap->end()`.
 * - If both entries exist, computes `fSecondScore = (float)pSecond->m_nWeight * m_fSecondScale` and `fFirstScore = (float)pFirst->m_nWeight * m_fFirstScale`, returning `fSecondScore` when `fSecondScore >= fFirstScore` and `fFirstScore` otherwise.
 * - Returns `0.0f` on x87 `ST(0)` if `g_pBlendEntryMap` is null or either key is not found.
 * 
 * Compiler Codegen:
 * - Using authentic MSVC 7.1 `std::map<int, SBlendEntry>` via `<map>` causes MSVC to stack-pack both `find` calls' key and iterator temporaries along with the `fild` and `fFirstScore` spills into an exact 8-byte frame (`sub esp, 0x8`, `68/68`).
 */

#include "je_common.h"
#include <map>

struct SBlendEntry {
    unsigned char m_pad[0x8];
    unsigned char m_nWeight;
    unsigned char m_pad2[0x7];
};

typedef std::map<int, SBlendEntry> CBlendEntryMap;

extern CBlendEntryMap* g_pBlendEntryMap;

static inline SBlendEntry* LookupBlendEntry(CBlendEntryMap* pMap, unsigned char nId) {
    if (pMap != 0) {
        CBlendEntryMap::iterator it = pMap->find((int)nId);
        if (it != pMap->end()) {
            return &it->second;
        }
    }
    return 0;
}

class CBlendWeightPair {
public:
    float GetMaxWeightedScore();

    unsigned char m_nFlags;
    unsigned char m_nFirstId;
    unsigned char m_nSecondId;
    unsigned char m_nPad;
    float m_fFirstScale;
    float m_fSecondScale;
};

float CBlendWeightPair::GetMaxWeightedScore() {
    CBlendEntryMap* pMap = g_pBlendEntryMap;
    SBlendEntry* pSecond = LookupBlendEntry(pMap, m_nSecondId);
    SBlendEntry* pFirst = LookupBlendEntry(pMap, m_nFirstId);

    if (pSecond != 0 && pFirst != 0) {
        float fSecondScore = (float)pSecond->m_nWeight * m_fSecondScale;
        float fFirstScore = (float)pFirst->m_nWeight * m_fFirstScale;
        if (fSecondScore >= fFirstScore) {
            return fSecondScore;
        }
        return fFirstScore;
    }

    return 0.0f;
}
