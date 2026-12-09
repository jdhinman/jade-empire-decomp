// Function: je_crt_004bd2c0
// Address:  0x004bd2c0 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:58:38.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd2c0
/*
 * Notes:
 * CEntryTable::HasEntry performs a linear scan over the embedded `CExoArrayList<CEntryRecord*>` at offset `+0x464` to test whether any valid record matches `nObjectID`, returning `1` if found or `0` otherwise.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CEntryTable*`, embedding `CExoArrayList<CEntryRecord*> m_Entries` at offset `+0x464` (`m_nNum` at `+0x464`, `m_nArraySize` at `+0x468`, `m_pElement` at `+0x46C`).
 * - `nObjectID` (stack arg 1): 32-bit unsigned object identifier to search for.
 * - `CEntryRecord`: stores `uint32_t m_nObjectID` at offset `+0x00`, where bit 31 (`0x80000000`) marks an invalid entry (`IsValid()` returns `(m_nObjectID & 0x80000000) == 0`).
 * - `g_pExoBase`: global engine base singleton holding `CExoDebug* m_pDebug` at `+0x08`.
 * 
 * Algorithm and Side Effects:
 * 1. Loops `i` from `0` while `i < m_Entries.m_nNum`.
 * 2. Evaluates `m_Entries[i]->IsValid()` (inlining `CExoArrayList::operator[]` with its bounds check asserting `exobase.h` line `0x72B`).
 * 3. If valid, indexes `m_Entries[i]` again and compares `m_Entries[i]->m_nObjectID == nObjectID`, returning `1` on match.
 * 4. Returns `0` (`xor eax, eax`) if no valid matching record exists.
 * 
 * Compiler Notes:
 * Returning `int` from `IsValid()` produces the exact 32-bit `shr eax, 0x1f; not eax; test al, 0x1` instruction sequence under MSVC 7.1 `/O2 /G7`, matching all 52 instructions identically.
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

    int HasEntry(uint32_t nObjectID);
};

int CEntryTable::HasEntry(uint32_t nObjectID) {
    for (int i = 0; i < m_Entries.m_nNum; i++) {
        if (m_Entries[i]->IsValid() && m_Entries[i]->m_nObjectID == nObjectID) {
            return 1;
        }
    }
    return 0;
}
