// Function: je_crt_004bd360
// Address:  0x004bd360 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:36:42.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd360
/*
 * Notes:
 * CEntryTable::FindEntryIndex performs a linear search across an embedded `CExoArrayList<CEntryRecord*>` at offset `+0x464` to find the index of the first valid entry whose `m_nObjectID` matches `nObjectID`, returning `-1` if no match exists.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CEntryTable*`, embedding `CExoArrayList<CEntryRecord*> m_Entries` at offset `+0x464` (`m_nNum` at `+0x464`, `m_nArraySize` at `+0x468`, `m_pElement` at `+0x46C`).
 * - `nObjectID` (stack arg 1): 32-bit unsigned object identifier to locate.
 * - `CEntryRecord`: stores `uint32_t m_nObjectID` at offset `+0x00`; bit 31 (`0x80000000`) denotes an invalid/inactive entry (`IsValid()` returns `(m_nObjectID & 0x80000000) == 0`).
 * - `g_pExoBase`: global engine base singleton providing `m_pDebug->Assert` at `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Loops `i` from `0` while `i < m_Entries.m_nNum`.
 * 2. Evaluates `m_Entries[i]->IsValid()` (inlining `CExoArrayList::operator[]` with its bounds assertion at line `0x72B` of `c:\backup\bioware\jadepc\commoninclude\exobase.h`).
 * 3. When valid, indexes `m_Entries[i]` a second time and compares `m_Entries[i]->m_nObjectID == nObjectID`, returning `i` immediately on match.
 * 4. Returns `-1` (`or eax, 0xffffffff`) if the loop completes without finding a valid matching record.
 * 
 * Compiler Notes:
 * Returning `int` (rather than `bool`) from `IsValid()` causes MSVC 7.1 `/O2 /G7` to emit `shr eax, 0x1f; not eax; test al, 0x1` instead of 8-bit `not al`, matching all 52 instructions identically.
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

struct CEntryRecord {
    uint32_t m_nObjectID;

    int IsValid() const {
        return (m_nObjectID & 0x80000000) == 0;
    }
};

struct CEntryTable {
    uint8_t m_pad00[0x464];
    CExoArrayList<CEntryRecord*> m_Entries;

    int FindEntryIndex(uint32_t nObjectID);
};

int CEntryTable::FindEntryIndex(uint32_t nObjectID) {
    for (int i = 0; i < m_Entries.m_nNum; i++) {
        if (m_Entries[i]->IsValid() && m_Entries[i]->m_nObjectID == nObjectID) {
            return i;
        }
    }
    return -1;
}
