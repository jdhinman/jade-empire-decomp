// Function: je_crt_004bd240
// Address:  0x004bd240 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:25:19.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd240
/*
 * Notes:
 * Retrieves the combat style type byte for a creature's currently active martial style (`CCreatureStyleAccessor::GetCurrentStyleType`, `0x004bd240`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CCreatureStyleAccessor*`): Creature instance containing `CExoArrayList<CKnownStyleEntry*> m_aKnownStyles` at `+0x464` (`m_nNum` at `+0x464`, `m_nArraySize` at `+0x468`, `m_pElements` at `+0x46C`) and `int m_nActiveStyleIndex` at `+0x584`.
 * - `CKnownStyleEntry`: Style entry struct holding `unsigned char m_nStyleType` at `+0x05`.
 * - `g_pExoDebug`: Global debug singleton (`+0x08` = `CExoDebugInternal*`) used for assertion reporting.
 * 
 * Algorithm & Edge Cases:
 * 1. Clamps negative `m_nActiveStyleIndex` to `0` to recover from uninitialized or unset style indices.
 * 2. Asserts via `g_pExoDebug->m_pInternal->Assert(9927, ".\\ccreature.cpp", "This creature knows no styles.")` if `m_aKnownStyles.m_nNum <= 0`.
 * 3. Indexes `m_aKnownStyles[m_nActiveStyleIndex]` (with inlined `CExoArrayList::operator[]` bounds assertion at `exobase.h:1835`) and returns `->m_nStyleType` in `AL`.
 */

#include "je_common.h"

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoDebug {
public:
    unsigned char m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

struct CKnownStyleEntry {
    unsigned char m_pad00[0x5];
    unsigned char m_nStyleType;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCreatureStyleAccessor {
public:
    unsigned char m_pad00[0x464];
    CExoArrayList<CKnownStyleEntry*> m_aKnownStyles;
    unsigned char m_pad470[0x114];
    int m_nActiveStyleIndex;

    unsigned char GetCurrentStyleType();
};

unsigned char CCreatureStyleAccessor::GetCurrentStyleType() {
    if (m_nActiveStyleIndex < 0) {
        m_nActiveStyleIndex = 0;
    }
    if (m_aKnownStyles.m_nNum <= 0) {
        g_pExoDebug->m_pInternal->Assert(9927, ".\\ccreature.cpp", "This creature knows no styles.");
    }
    return m_aKnownStyles[m_nActiveStyleIndex]->m_nStyleType;
}
