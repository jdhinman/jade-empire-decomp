// Function: je_crt_0058b720
// Address:  0x0058b720 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:47:57.444Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b720
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora engine's managed pointer-array container (`CExoManagedList::DeleteEntryAt` in `Engine_Runtime_CRT.cpp`). Removes and frees the heap-allocated entry at index `nIndex`, optionally calling `DetachEntry` first to unlink it from companion structures before invoking `operator delete` and compacting the array.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CExoManagedList*` in `ecx` (preserved in `edi`).
 * - `nIndex` (`int`, `[esp+0x4]`): zero-based element index to delete.
 * - `bDetach` (`int`, `[esp+0x8]`): non-zero to invoke `DetachEntry` (`0x58b4c0`) before freeing (`ret 0x8`).
 * - `+0x00` (`m_nCount`, `int`): active element count; `+0x08` (`m_pElements`, `T**`): heap array of entry pointers.
 * - `g_pExoBase` (`0x76c588`) -> `+0x08` (`m_pExoDebug`): debug assert handler (`0x6531f0`, line `1835` / `0x72b`, `"../commoninclude\\exobase.h"`).
 * 
 * Algorithm & Side Effects:
 * 1. Early-exits if `nIndex >= m_nCount`.
 * 2. If `bDetach != 0`, accesses `ElementAt(nIndex)` (checking `nIndex < 0` since `nIndex < m_nCount` is already known) and calls `DetachEntry(m_pElements[nIndex])` (`0x58b4c0`).
 * 3. Re-checks both bounds `nIndex < 0 || nIndex >= m_nCount` (since `DetachEntry` may have modified `m_nCount`), frees `m_pElements[nIndex]` via `operator delete` (`0x6b2306`), and calls `EraseIndex(nIndex)` (`0x57ebe0`).
 * 
 * Modding & Codegen Notes:
 * The inline bounds-checked `operator[]` / `ElementAt` helper explains why the first check only tests `nIndex < 0` (MSVC CSEs away `nIndex >= m_nCount`) while the second re-checks both after `DetachEntry`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoPtrEntry {
    int m_nData;
};

class CExoManagedList {
public:
    int m_nCount;
    int m_nAllocated;
    CExoPtrEntry** m_pElements;

    void DetachEntry(CExoPtrEntry* pEntry);
    void EraseIndex(int nIndex);

    CExoPtrEntry*& ElementAt(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void DeleteEntryAt(int nIndex, int bDetach);
};

void CExoManagedList::DeleteEntryAt(int nIndex, int bDetach) {
    if (nIndex >= m_nCount) {
        return;
    }
    if (bDetach) {
        DetachEntry(ElementAt(nIndex));
    }
    delete ElementAt(nIndex);
    EraseIndex(nIndex);
}
