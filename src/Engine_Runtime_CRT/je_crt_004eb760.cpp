// Function: je_crt_004eb760
// Address:  0x004eb760 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:36:26.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb760
/*
 * Notes:
 * Subsystem: Key-Value Mapping Table Lookup (`CMappingTable`, `CExoArrayList<CMappingEntry*>`).
 * 
 * Role: `CMappingTable::FindValueByKey(int nKey)` (`__thiscall`, 1 stack parameter) linearly searches the table's `CExoArrayList<CMappingEntry*>` for the first entry whose key field matches `nKey`, returning its associated value field or `-1` if no entry matches.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `edi`): Owning table object.
 *   - `+0xa10`: `CExoArrayList<CMappingEntry*> m_aEntries` (`m_nNum` at `+0xa10`, `m_nAllocated` at `+0xa14`, `m_pElements` at `+0xa18`).
 * - `CMappingEntry`:
 *   - `+0x04`: `int m_nKey` — compared against `nKey`.
 *   - `+0x08`: `int m_nValue` — returned on match.
 * - `nKey` (`[esp+0x14]` after callee-saved pushes, cached in `ebp`): Lookup key.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `int nCount = m_aEntries.m_nNum` (`ebx`) and initializes `nResult = -1` (`or eax, 0xffffffff`). If `nCount <= 0`, skips the loop and returns `-1`.
 * 2. Loops `i` (`esi`) from `0` to `nCount - 1`, accessing `m_aEntries[i]` with inlined `CExoArrayList::operator[]` bounds checking (`exobase.h` line `0x72b`).
 * 3. When `m_aEntries[i]->m_nKey == nKey`, re-indexes `m_aEntries[i]` (second inlined bounds check) to read `m_nValue`, breaks out of the loop, and returns `nResult`.
 * 
 * Compiler Codegen Notes:
 * Caching `nCount = m_aEntries.m_nNum` and using `nResult = -1` with `break` reproduces MSVC 7.1 `/O2` shrink-wrapping of `push ebp`, the pre-loop `or eax, -1` for the empty-array fast path, and the duplicate `operator[]` bounds check on match.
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
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CMappingEntry {
    unsigned char m_pad00[0x4];
    int m_nKey;
    int m_nValue;
};

class CMappingTable {
public:
    unsigned char m_pad00[0xa10];
    CExoArrayList<CMappingEntry*> m_aEntries;

    int FindValueByKey(int nKey);
};

int CMappingTable::FindValueByKey(int nKey) {
    int nCount = m_aEntries.m_nNum;
    int nResult = -1;
    for (int i = 0; i < nCount; ++i) {
        if (m_aEntries[i]->m_nKey == nKey) {
            nResult = m_aEntries[i]->m_nValue;
            break;
        }
    }
    return nResult;
}
