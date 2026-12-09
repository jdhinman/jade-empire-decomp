// Function: je_crt_004714f0
// Address:  0x004714f0 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:06:22.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004714f0
/*
 * Notes:
 * CKeyRegistry::BinarySearchKey performs a binary search over the inclusive range `[nLow, nHigh]` of the sorted global `CExoArrayList<SKeyNode*>` (`g_KeyNodes`) to locate `nKey`, returning its index or `-1` if absent.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CKeyRegistry*` (unused; operates on global `g_KeyNodes`).
 * - `nKey` (stack arg 1): 32-bit unsigned search key.
 * - `nLow` (stack arg 2) and `nHigh` (stack arg 3): signed 32-bit inclusive search bounds (`ret 0xc`).
 * - `g_KeyNodes`: global `CExoArrayList<SKeyNode*>` (`m_nNum` at `+0x00`, `m_pElement` at `+0x08`) whose elements store `uint32_t m_nKey` at `+0x00`.
 * - `g_pExoBase`: global engine base singleton holding `CExoDebug* m_pDebug` at `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Loops while `nLow <= nHigh`.
 * 2. Computes midpoint `nMid = nLow + (nHigh - nLow) / 2` (signed division by 2).
 * 3. Compares `nKey == g_KeyNodes[nMid]->m_nKey` (with inlined `operator[]` bounds check asserting `exobase.h` line `0x72B`); returns `nMid` on exact match.
 * 4. Otherwise indexes `g_KeyNodes[nMid]` again and compares `nKey < g_KeyNodes[nMid]->m_nKey` (unsigned `jae`): sets `nHigh = nMid - 1` if less, or `nLow = nMid + 1` if greater.
 * 5. Returns `-1` (`or eax, 0xffffffff`) when the search interval becomes empty.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` lowers `(nHigh - nLow) / 2` to `cdq; sub eax, edx; mov esi, eax; sar esi, 1`, reuses the sign flag from `add esi, edi` directly for the `nMid < 0` check (`js`), and updates `nHigh`/`nLow` via `lea`.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct SKeyNode {
    uint32_t m_nKey;
    int m_nRefCount;
};

extern CExoArrayList<SKeyNode*> g_KeyNodes;

struct CKeyRegistry {
    int BinarySearchKey(uint32_t nKey, int nLow, int nHigh);
};

int CKeyRegistry::BinarySearchKey(uint32_t nKey, int nLow, int nHigh) {
    while (nLow <= nHigh) {
        int nMid = nLow + (nHigh - nLow) / 2;
        if (nKey == g_KeyNodes[nMid]->m_nKey) {
            return nMid;
        }
        if (nKey < g_KeyNodes[nMid]->m_nKey) {
            nHigh = nMid - 1;
        } else {
            nLow = nMid + 1;
        }
    }
    return -1;
}
