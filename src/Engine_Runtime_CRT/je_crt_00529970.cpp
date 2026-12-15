// Function: je_crt_00529970
// Address:  0x00529970 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:48:38.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529970
/*
 * Notes:
 * CAnimTrackContainer::RemoveEntry (Engine_Runtime_CRT.cpp) removes an element by index from an embedded `CExoArrayList`-style pointer array at `this+0x64` and optionally deletes the removed polymorphic entry.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 2 stack args `int nIndex`, `int bDelete`, callee cleans 8 bytes via `ret 8`).
 * - `this+0x64` (`CAnimTrackArray m_aEntries`): `{ int m_nCount; int m_nAllocated; CAnimTrackEntry** m_pElements; }`.
 * - `CAnimTrackEntry`: polymorphic object with virtual destructor at vtable slot 0.
 * 
 * Algorithm and side effects:
 * 1. Validates `0 <= nIndex < m_aEntries.m_nCount`; returns `0` immediately if out of bounds.
 * 2. Reads `pEntry = m_aEntries[nIndex]` and calls `m_aEntries.RemoveAt(nIndex)` to shift subsequent pointers down and decrement `m_nCount`.
 * 3. If `bDelete` is non-zero and `pEntry` is non-null, invokes the scalar deleting destructor (`delete pEntry`).
 * 4. Returns `1` on success.
 * 
 * Codegen:
 * - `CAnimTrackArray::operator[]` contains the standard BioWare `exobase.h` bounds-check `CExoDebug::Assert` call; although MSVC 7.1 (`/O2`) eliminates the unreachable assert path after the outer bounds check, its early IR presence drives callee-saved allocation (`edi` for `nIndex`, `esi` for `&m_aEntries`, `ebx` for `pEntry`), `ecx` for `m_pElements`, and `cmp dword ptr [esp+0x14], 0`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CAnimTrackEntry {
public:
    virtual ~CAnimTrackEntry();
};

class CAnimTrackArray {
public:
    int m_nCount;
    int m_nAllocated;
    CAnimTrackEntry** m_pElements;

    void RemoveAt(int nIndex);

    CAnimTrackEntry*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x7ee, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CAnimTrackContainer {
public:
    unsigned char m_pad00[0x64];
    CAnimTrackArray m_aEntries;

    int RemoveEntry(int nIndex, int bDelete);
};

int CAnimTrackContainer::RemoveEntry(int nIndex, int bDelete) {
    if (nIndex < 0 || nIndex >= m_aEntries.m_nCount) {
        return 0;
    }

    CAnimTrackEntry* pEntry = m_aEntries[nIndex];
    m_aEntries.RemoveAt(nIndex);
    if (bDelete && pEntry) {
        delete pEntry;
    }
    return 1;
}
