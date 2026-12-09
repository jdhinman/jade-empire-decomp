// Function: je_res_00698d10
// Address:  0x00698d10 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:23:25.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00698d10
/*
 * Notes:
 * Performs a step-halving binary search over a sorted integer key table to locate the greatest index whose key is less than or equal to a target key, with optional exact-match enforcement.
 * 
 * Subsystem & Role:
 * Part of the resource/keyframe lookup table subsystem (`CSortedKeyTable::FindKeyIndex`). Finds the enclosing interval index for a sorted key array (such as resource IDs, BIF/ERF key indices, or animation time stamps), returning either the floor index or `-1` when an exact match is requested and absent.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CSortedKeyTable*` containing:
 *   - `+0x68`: `int m_nEntryCount`
 *   - `+0x74`: `int* m_pKeys` (sorted ascending array of 32-bit signed integers)
 * - `nTargetKey` (`int`): key value to search for.
 * - `bExactMatch` (`int`): when `1`, requires `m_pKeys[nIndex] == nTargetKey`, returning `-1` otherwise.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nIndex = 0` and `nStep = m_nEntryCount >> 1`.
 * 2. While `nIndex >= 0 && nIndex < m_nEntryCount`:
 *    - Computes `bLe = (m_pKeys[nIndex] <= nTargetKey)` and `bNextGt = (nIndex >= nCount - 1) ? 1 : (m_pKeys[nIndex + 1] > nTargetKey)`.
 *    - If `bLe == 1 && bNextGt == 1`, returns `-1` if `bExactMatch == 1 && m_pKeys[nIndex] != nTargetKey`, else returns `nIndex`.
 *    - If `bNextGt == 0`, advances `nIndex += nStep; nStep >>= 1;`; else if `bLe == 0`, retreats `nIndex -= nStep; nStep >>= 1;`.
 *    - Clamps `nStep` to at least `1`.
 * 3. After loop exit, returns `0` if `nIndex < 0`, else `m_nEntryCount - 1`. Pure read-only search with no side effects.
 * 
 * Edge Cases & Invariants:
 * - Targets smaller than `m_pKeys[0]` walk `nIndex` below `0` and clamp to `0`; targets larger than the last key walk past `nCount - 1` and clamp to `nCount - 1`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 spills `this` to a 4-byte stack slot (`push ecx`), keeps `nCount` in `ebp`, `nStep` in `esi`, and `nIndex` in `eax`, and short-circuits the loop-exit `nIndex < 0` test into an inline `xor eax, eax; ret 8` epilogue.
 */

class CSortedKeyTable {
public:
    unsigned char m_pad00[0x68];
    int m_nEntryCount;
    unsigned char m_pad6C[0x8];
    int* m_pKeys;

    int FindKeyIndex(int nTargetKey, int bExactMatch);
};

int CSortedKeyTable::FindKeyIndex(int nTargetKey, int bExactMatch) {
    int nCount = m_nEntryCount;
    int nIndex = 0;
    int nStep = nCount >> 1;

    while (nIndex >= 0 && nIndex < nCount) {
        int bLe = (m_pKeys[nIndex] <= nTargetKey) ? 1 : 0;
        int bNextGt;
        if (nIndex >= nCount - 1) {
            bNextGt = 1;
        } else {
            bNextGt = (m_pKeys[nIndex + 1] > nTargetKey) ? 1 : 0;
        }

        if (bLe == 1 && bNextGt == 1) {
            if (bExactMatch == 1) {
                if (m_pKeys[nIndex] != nTargetKey) {
                    return -1;
                }
            }
            return nIndex;
        }

        if (bNextGt == 0) {
            nIndex += nStep;
            nStep >>= 1;
        } else if (bLe == 0) {
            nIndex -= nStep;
            nStep >>= 1;
        }

        if (nStep < 1) {
            nStep = 1;
        }
    }

    if (nIndex < 0) {
        return 0;
    }
    return nCount - 1;
}
