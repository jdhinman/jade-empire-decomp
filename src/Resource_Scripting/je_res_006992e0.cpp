// Function: je_res_006992e0
// Address:  0x006992e0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:16:53.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006992e0
/*
 * Notes:
 * Subsystem: Resource / Interval Span Index (`CIntervalSpanIndex::FindBestMatchingItem`).
 * 
 * Role:
 * Scans an array of indexed interval/point items and returns the index of the matching item with the smallest score strictly greater than `nMinScore`, or `-1` if no item qualifies. Items with an explicit end bound (`m_pItemEnd[i] != -1`) match when `nTargetPos` falls within `[m_pItemStart[i], m_pItemEnd[i]]`; point items (`m_pItemEnd[i] == -1`) match when `m_pItemStart[i]` lies within the half-open region range `[m_pRegionStart[nRegionIndex], m_pRegionEnd[nRegionIndex])`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, `CIntervalSpanIndex*`):
 *   - `+0x3c`: `int* m_pRegionStart` — per-region inclusive start bounds.
 *   - `+0x40`: `int* m_pRegionEnd` — per-region exclusive end bounds.
 *   - `+0x50`: `int m_nItemCount` — number of items to scan.
 *   - `+0x54`: `int* m_pItemStart` — item start positions (or point positions).
 *   - `+0x58`: `int* m_pItemEnd` — item inclusive end positions (`-1` for region-tested point items).
 *   - `+0x5c`: `int* m_pItemScore` — item score/priority values.
 * - `int nRegionIndex` (`[esp+0x18]`): region index used when `m_pItemEnd[i] == -1`.
 * - `int nTargetPos` (`[esp+0x1c]`): query position tested against closed item spans.
 * - `int nMinScore` (`[esp+0x20]`): strict lower bound on acceptable item scores.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nBestIndex = -1` and `nBestScore = 0x7fffffff`, skipping the loop if `m_nItemCount <= 0`.
 * 2. Iterates `i = 0 .. m_nItemCount - 1` using pointer-difference strength reduction (`m_pItemEnd - m_pItemStart` cached on stack).
 * 3. Filters each item by either closed span `[start, end]` or region interval `[regionStart, regionEnd)`, then updates `(nBestScore, nBestIndex)` whenever `nScore > nMinScore && nBestScore > nScore`.
 * 4. Pure read-only query; no state mutated.
 * 
 * Edge Cases & Codegen:
 * - Splitting the two `continue` guards (`nTargetPos < start` and `nTargetPos > end`) and writing `nBestScore > nScore` matches MSVC 7.1's exact `jg` branch polarity and `cmp [esp+0x10], edx; jle` comparison order.
 */

class CIntervalSpanIndex {
public:
    unsigned char m_pad00[0x3c];
    int* m_pRegionStart;
    int* m_pRegionEnd;
    unsigned char m_pad44[0x0c];
    int m_nItemCount;
    int* m_pItemStart;
    int* m_pItemEnd;
    int* m_pItemScore;

    int FindBestMatchingItem(int nRegionIndex, int nTargetPos, int nMinScore);
};

int CIntervalSpanIndex::FindBestMatchingItem(int nRegionIndex, int nTargetPos, int nMinScore) {
    int nBestIndex = -1;
    int nBestScore = 0x7fffffff;

    for (int i = 0; i < this->m_nItemCount; ++i) {
        if (this->m_pItemEnd[i] != -1) {
            if (nTargetPos < this->m_pItemStart[i]) {
                continue;
            }
            if (nTargetPos > this->m_pItemEnd[i]) {
                continue;
            }
        } else {
            if (this->m_pItemStart[i] < this->m_pRegionStart[nRegionIndex] ||
                this->m_pItemStart[i] >= this->m_pRegionEnd[nRegionIndex]) {
                continue;
            }
        }

        int nScore = this->m_pItemScore[i];
        if (nScore > nMinScore && nBestScore > nScore) {
            nBestScore = nScore;
            nBestIndex = i;
        }
    }

    return nBestIndex;
}
