// Function: je_crt_00501ef0
// Address:  0x00501ef0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:56:14.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501ef0
/*
 * Notes:
 * Subsystem / Role:
 * Fixed-index array accessor (`CCreatureStatsTable::GetStatValue37`) in `Engine_Runtime_CRT.cpp`. Returns element `37` (`0x25`) from an embedded `CExoArray<int>`, with `CExoArray<int>::operator[]` inlined from `c:\backup\bioware\jadepc\commoninclude\exobase.h` (line 1835 / `0x72b`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`, 0 stack args): pointer to `CCreatureStatsTable` (or owner object containing `CExoArray<int>` at `+0x04`):
 *   - `+0x04`: `int m_aStatValues.m_nNumElements` — current element count checked against `0x25`.
 *   - `+0x08`: `int m_aStatValues.m_nAllocatedElements` — allocated capacity.
 *   - `+0x0c`: `int* m_aStatValues.m_pElements` — pointer to contiguous 32-bit integer array; element `0x25` is at byte offset `+0x94` (`37 * 4`).
 * - Global `g_pExoBase` (`0x0076c588`): pointer to `CExoBase`, whose `+0x08` field holds `CExoDebug* m_pExoDebug`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_aStatValues.m_nNumElements > 0x25` (the `nIndex < 0` check is constant-folded away since `0x25 >= 0`).
 * 2. If `m_nNumElements <= 0x25`, invokes `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)`.
 * 3. Loads and returns `m_aStatValues.m_pElements[0x25]` (`[m_pElements + 0x94]`) in `EAX`.
 * 
 * Edge Cases & Codegen Notes:
 * - As with other `CExoArray` accessors, the assertion does not clamp or abort on out-of-bounds access.
 * - MSVC 7.1 `/O2` tail-duplicates the return load across both branches, using `ECX` on the post-assert path and `EDX` on the fast path.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArray {
public:
    int m_nNumElements;
    int m_nAllocatedElements;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCreatureStatsTable {
public:
    unsigned char m_pad00[4];
    CExoArray<int> m_aStatValues;

    int GetStatValue37();
};

int CCreatureStatsTable::GetStatValue37() {
    return m_aStatValues[0x25];
}
