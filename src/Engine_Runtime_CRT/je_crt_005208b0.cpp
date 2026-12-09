// Function: je_crt_005208b0
// Address:  0x005208b0 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:47:04.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005208b0
/*
 * Notes:
 * Subsystem: Keyed Pair Lookup Table (`CKeyedPairList`, `CExoArrayList<CKeyedPair>`).
 * 
 * Role: `CKeyedPairList::FindByKey(int nKey, int* pnFirst, int* pnSecond)` (`__thiscall`, 3 stack parameters) performs a linear scan over a `CExoArrayList` of 12-byte `CKeyedPair` records looking for an entry matching `nKey`, writing its pair of values into optional output pointers and returning `1` on hit or zeroing outputs and returning `0` on miss.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `ebx`): Container object.
 *   - `+0x2c`: `CExoArrayList<CKeyedPair> m_aEntries` (`m_nNum` at `+0x2c`, `m_nAllocated` at `+0x30`, `m_pElements` at `+0x34`).
 * - `CKeyedPair` (12 bytes):
 *   - `+0x00`: `int m_nFirst` — written to `*pnFirst` on match.
 *   - `+0x04`: `int m_nSecond` — written to `*pnSecond` on match.
 *   - `+0x08`: `int m_nKey` — compared against `nKey`.
 * - `nKey` (`[esp+0x14]`): Lookup key.
 * - `pnFirst` (`[esp+0x18]`) and `pnSecond` (`[esp+0x1c]`): Optional output pointers (null-checked on both hit and miss paths).
 * 
 * Algorithm & Side Effects:
 * 1. Caches `int nCount = m_aEntries.m_nNum` in `ebp`. If `nCount <= 0`, skips the loop.
 * 2. Iterates `i` (`edi`) from `0` to `nCount - 1`, accessing `CKeyedPair& entry = m_aEntries[i]` with inlined `CExoArrayList::operator[]` bounds checking (`../commoninclude\exobase.h` line `0x72b`).
 * 3. If `entry.m_nKey == nKey`, populates `*pnFirst` and `*pnSecond` when non-null and returns `1`.
 * 4. If no entry matches, sets `*pnFirst = 0` and `*pnSecond = 0` when non-null and returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` strength-reduces the 12-byte element stride (`esi += 0xc`) alongside `edi` and checks `test esi, esi; jl` for the `i < 0` half of the inlined bounds check.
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

struct CKeyedPair {
    int m_nFirst;
    int m_nSecond;
    int m_nKey;
};

class CKeyedPairList {
public:
    unsigned char m_pad00[0x2c];
    CExoArrayList<CKeyedPair> m_aEntries;

    int FindByKey(int nKey, int* pnFirst, int* pnSecond);
};

int CKeyedPairList::FindByKey(int nKey, int* pnFirst, int* pnSecond) {
    int nCount = m_aEntries.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        CKeyedPair& entry = m_aEntries[i];
        if (entry.m_nKey == nKey) {
            if (pnFirst) {
                *pnFirst = entry.m_nFirst;
            }
            if (pnSecond) {
                *pnSecond = entry.m_nSecond;
            }
            return 1;
        }
    }

    if (pnFirst) {
        *pnFirst = 0;
    }
    if (pnSecond) {
        *pnSecond = 0;
    }
    return 0;
}
