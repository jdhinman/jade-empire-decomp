// Function: je_crt_00429960
// Address:  0x00429960 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:34:41.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429960
/*
 * Notes:
 * CPropertyTable::SetFlagsByName (0x00429960, 182 B) is a __thiscall updater called from game logic (0x004928e0) that iterates an embedded CExoArrayList of 0x3C-byte property entries and writes a 16-bit flags word to every entry matching the given CExoString key (sister of 0x00429ae0).
 * 
 * Parameters and layout:
 * - this (ecx): CPropertyTable* containing CExoArrayList<CPropertyEntry> m_aEntries at +0x220 (m_nNum at +0x220, m_pElement at +0x228).
 * - Each 0x3C-byte CPropertyEntry holds CExoString m_sName at +0x10 and uint16_t m_nFlags at +0x30.
 * - sName (arg0): const CExoString& lookup key; nFlags (arg1): uint16_t value written to +0x30.
 * 
 * Algorithm and edge cases:
 * - Guarded by !sName.IsEmpty() (sName.m_sString != NULL && sName.m_sString[0] != '\0').
 * - Iterates i = 0 .. m_aEntries.m_nNum - 1 via inlined CExoArrayList::operator[] (asserting at exobase.h line 0x72b / 1835).
 * - Compares m_aEntries[i].m_sName == sName via CExoString::operator== (0x00653860) and writes nFlags into m_aEntries[i].m_nFlags without breaking early.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) hoists nFlags into bp outside the loop and strength-reduces i * 0x3C into edi (testing edi < 0 in place of i < 0) across all 54 instructions with zero stack frame (ret 0x8).
 */

#include "je_common.h"

struct CExoStringObj {
    char* m_sString;
    uint32_t m_nBufferLength;

    int IsEmpty() const {
        return m_sString == 0 || m_sString[0] == '\0';
    }

    int operator==(const CExoStringObj& other) const;
};

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CPropertyEntry {
    uint8_t m_pad00[0x10];
    CExoStringObj m_sName; // +0x10
    uint8_t m_pad18[0x18];
    uint16_t m_nFlags;     // +0x30
    uint8_t m_pad32[0xA];
}; // size 0x3C

struct CPropertyTable {
    uint8_t m_pad00[0x220];
    CExoArrayList<CPropertyEntry> m_aEntries; // +0x220

    void SetFlagsByName(const CExoStringObj& sName, uint16_t nFlags);
};

void CPropertyTable::SetFlagsByName(const CExoStringObj& sName, uint16_t nFlags) {
    if (!sName.IsEmpty()) {
        for (int i = 0; i < m_aEntries.m_nNum; ++i) {
            if (m_aEntries[i].m_sName == sName) {
                m_aEntries[i].m_nFlags = nFlags;
            }
        }
    }
}
