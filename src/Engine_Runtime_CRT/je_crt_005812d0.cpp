// Function: je_crt_005812d0
// Address:  0x005812d0 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:16:23.858Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005812d0
/*
 * Notes:
 * Subsystem: Ordered Entry / Score List Search (`CScoreList`, `CScoreEntry`, `CExoArrayList`).
 * 
 * Role: `CScoreList::FindFirstAtLeast(int nValue)` (`__thiscall`, 1 stack parameter) scans the `CExoArrayList<CScoreEntry*>` either forward (from `0` to `m_nNum - 1`) or backward (from `m_nNum - 1` down to `0`) based on `m_bSearchForward`, returning the index of the first entry whose `m_nThreshold >= nValue`, or `-1` if none qualifies.
 * 
 * Parameters & Key Struct Offsets (`CScoreList`):
 * - `this` (`ecx`, preserved in `edi`): List container.
 *   - `+0x0`: `CExoArrayList<CScoreEntry*> m_aEntries` (`m_nNum` at `+0x0`, `m_nAllocated` at `+0x4`, `m_pElements` at `+0x8`).
 *   - `+0xc`: `int m_bSearchForward` — non-zero scans forward; zero scans backward.
 * - `CScoreEntry`: `int m_nThreshold` at `+0x14`.
 * - `nValue` (`[esp+0x10]`, cached in `ebx` inside each non-empty loop): Lower bound threshold.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bSearchForward != 0`, loops `i` (`esi`) from `0` while `i < m_aEntries.m_nNum`, returning `i` on the first entry with `m_aEntries[i]->m_nThreshold >= nValue`.
 * 2. Otherwise loops `i` (`esi`) from `m_aEntries.m_nNum - 1` down to `0`, returning `i` on the first entry with `m_aEntries[i]->m_nThreshold >= nValue`.
 * 3. Each `m_aEntries[i]` access runs the inlined `CExoArrayList::operator[]` bounds check (`../commoninclude\exobase.h` line `0x72b`). Returns `-1` (`or eax, 0xffffffff`) if no entry matches.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shares the matched return epilogue (`mov eax, esi`) between both loops and emits `sub esi, 1; jns` for the backward loop termination test.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CScoreEntry {
    unsigned char m_pad00[0x14];
    int m_nThreshold;
};

class CScoreList {
public:
    CExoArrayList<CScoreEntry*> m_aEntries;
    int m_bSearchForward;

    int FindFirstAtLeast(int nValue);
};

int CScoreList::FindFirstAtLeast(int nValue) {
    if (m_bSearchForward) {
        for (int i = 0; i < m_aEntries.m_nNum; ++i) {
            if (m_aEntries[i]->m_nThreshold >= nValue) {
                return i;
            }
        }
    } else {
        for (int i = m_aEntries.m_nNum - 1; i >= 0; --i) {
            if (m_aEntries[i]->m_nThreshold >= nValue) {
                return i;
            }
        }
    }
    return -1;
}
