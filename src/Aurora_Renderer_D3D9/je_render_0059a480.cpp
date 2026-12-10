// Function: je_render_0059a480
// Address:  0x0059a480 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:43:43.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a480
/*
 * Notes:
 * FindResourceByName (`__cdecl`) looks up a `CResourceHashEntry*` by case-insensitive name (`szName`) in a globally sorted pointer table (`g_ppHashEntries` at 0x0076eca0, length `g_nHashEntryCount` at 0x0076eca4). Each entry stores its name string at offset `+0x6c` and a precomputed 16-bit name hash (`uint16_t m_nNameHash`) at offset `+0xa2`.
 * 
 * First, it initializes `nLow = 0`, `nHigh = g_nHashEntryCount - 1`, and computes the 16-bit target hash via `ComputeNameHash16(szName)` (0x00599500), zero-extended into a 32-bit `int32_t`. It then performs standard binary search (`while (nHigh >= nLow)`, `nMid = (nLow + nHigh) / 2`) comparing `nHash` against `g_ppHashEntries[nMid]->m_nNameHash`.
 * 
 * Because multiple resource names can share the same 16-bit hash, on a hash match (`nHash == nMidHash`) it scans linearly in both directions across the contiguous collision run:
 * 1. Backward from `i = nMid` down to `nLow`, breaking on the first entry whose hash differs and returning `pEntry` if `_stricmp(szName, pEntry->m_szName) == 0` (0x006b56cc).
 * 2. Forward from `j = nMid + 1` up to `nHigh`, similarly breaking on hash mismatch and returning `pEntry` on case-insensitive match.
 * 
 * If no exact name matches in the collision run (or binary search exhausts the range), it returns null. Under MSVC 7.1 `/O2`, widening `nHash` to `int32_t` and writing the forward scan as `if (j <= nHigh) { do { ... } while (j <= nHigh); }` places the three tail epilogues (`ebp`, `edi`, `0`) in the exact target order for a 109/109 byte match.
 */

#include "je_common.h"

struct CResourceHashEntry {
    uint8_t m_pad00[0x6C];
    char m_szName[0x36];
    uint16_t m_nNameHash;
};

extern CResourceHashEntry** g_ppHashEntries;
extern int32_t g_nHashEntryCount;

extern "C" uint16_t __cdecl ComputeNameHash16(const char* szName);
extern "C" int32_t __cdecl _stricmp(const char* szA, const char* szB);

CResourceHashEntry* __cdecl FindResourceByName(const char* szName) {
    int32_t nLow = 0;
    int32_t nHigh = g_nHashEntryCount - 1;
    int32_t nHash = ComputeNameHash16(szName);

    while (nHigh >= nLow) {
        int32_t nMid = (nLow + nHigh) / 2;
        int32_t nMidHash = g_ppHashEntries[nMid]->m_nNameHash;

        if (nHash == nMidHash) {
            for (int32_t i = nMid; i >= nLow; --i) {
                CResourceHashEntry* pEntry = g_ppHashEntries[i];
                if (pEntry->m_nNameHash != nHash) {
                    break;
                }
                if (_stricmp(szName, pEntry->m_szName) == 0) {
                    return pEntry;
                }
            }

            int32_t j = nMid + 1;
            if (j <= nHigh) {
                do {
                    CResourceHashEntry* pEntry = g_ppHashEntries[j];
                    if (pEntry->m_nNameHash != nHash) {
                        break;
                    }
                    if (_stricmp(szName, pEntry->m_szName) == 0) {
                        return pEntry;
                    }
                    ++j;
                } while (j <= nHigh);
            }

            return 0;
        }

        if (nHash < nMidHash) {
            nHigh = nMid - 1;
        } else {
            nLow = nMid + 1;
        }
    }

    return 0;
}
