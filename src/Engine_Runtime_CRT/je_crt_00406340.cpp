// Function: je_crt_00406340
// Address:  0x00406340 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:10:58.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406340
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora resource/index lookup table (`CResourceIndexTable::FindEntryIndex` in `Engine_Runtime_CRT.cpp`). Performs an iterative binary search over a sorted global `CExoArrayList<CIndexedResourceEntry*>` to locate the entry matching an unsigned 32-bit key within `[nLow, nHigh]`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: unused (`__thiscall`, `ret 0xc`); `(unsigned int nKey, int nLow, int nHigh)` on stack.
 * - `g_aIndexedResources` (`0x76ac60` = `m_nNum`, `0x76ac68` = `m_pElements`): global `CExoArrayList` of `CIndexedResourceEntry*` sorted ascending by `m_nKey` (`+0x00`, `unsigned int`).
 * - `g_pExoBase` (`0x76c588`) -> `+0x08` (`m_pDebug`): debug assert handler invoked at `../commoninclude\exobase.h` line `1835` (`0x72b`) if `nMid` falls outside `[0, m_nNum)`.
 * 
 * Algorithm & Side Effects:
 * 1. Increments `nHigh++` in-place as the exclusive upper bound and initializes `nMid = nLow`.
 * 2. While `nLow < nHigh`:
 *    - Computes `nMid = (nLow + nHigh) / 2` (signed division by 2 via `cdq; sub eax, edx; sar esi, 1`).
 *    - Reads `nCurKey = g_aIndexedResources[nMid]->m_nKey` (with bounds-checked `operator[]`).
 *    - If `nKey < nCurKey`, narrows `nHigh = nMid`; else if `nKey > nCurKey`, advances `nLow = ++nMid` (ensuring `nMid` points to the upper insertion index if the loop terminates); else (`nKey == nCurKey`) breaks immediately.
 * 3. Returns the final `nMid` index (equal to `nLow` if the initial range was empty).
 * 
 * Modding & Codegen Notes:
 * Pure read-only lookup helper; callers typically verify `g_aIndexedResources[idx]->m_nKey == nKey` after return. MSVC 7.1 shrink-wraps `push ebp; push esi` inside the `nLow < nEnd` loop guard and emits unsigned `jae`/`jbe` comparisons for `unsigned int nKey`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CIndexedResourceEntry {
    unsigned int m_nKey;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern CExoArrayList<CIndexedResourceEntry*> g_aIndexedResources;

class CResourceIndexTable {
public:
    int FindEntryIndex(unsigned int nKey, int nLow, int nHigh);
};

int CResourceIndexTable::FindEntryIndex(unsigned int nKey, int nLow, int nHigh) {
    nHigh++;
    int nMid = nLow;
    while (nLow < nHigh) {
        nMid = (nLow + nHigh) / 2;
        unsigned int nCurKey = g_aIndexedResources[nMid]->m_nKey;
        if (nKey < nCurKey) {
            nHigh = nMid;
        } else if (nKey > nCurKey) {
            nLow = ++nMid;
        } else if (nKey == nCurKey) {
            break;
        }
    }
    return nMid;
}
