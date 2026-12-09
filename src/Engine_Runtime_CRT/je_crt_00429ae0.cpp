// Function: je_crt_00429ae0
// Address:  0x00429ae0 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:23:39.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429ae0
/*
 * Notes:
 * CPropertyTable::SetValueByName (0x00429ae0, 180 B) is a __thiscall updater called from the rendering subsystem (0x0055a130) that scans an embedded CExoArrayList of 0x3C-byte property records and updates the integer value of every entry whose string name matches the supplied key.
 * 
 * Parameters and layout:
 * - this (ecx): CPropertyTable* containing CExoArrayList<CPropertyEntry> m_aEntries at +0x220 (m_nNum at +0x220, m_nArraySize at +0x224, m_pElement at +0x228).
 * - Each CPropertyEntry (0x3C bytes) stores a CExoString m_sName at +0x10 and an int32 m_nValue at +0x38.
 * - sName (arg0): const CExoString& key to match; nValue (arg1): int32 value to store.
 * 
 * Algorithm and edge cases:
 * - Guarded by !sName.IsEmpty() (checks sName.m_sString != NULL && sName.m_sString[0] != '\0'); returns immediately on empty strings.
 * - Iterates i = 0 .. m_aEntries.m_nNum - 1, indexing via CExoArrayList::operator[] (which asserts via g_pExoBase->m_pDebug->WriteAssert at exobase.h line 0x72b / 1835 when out of range).
 * - Compares m_aEntries[i].m_sName == sName via CExoString::operator== (0x00653860); on match, re-indexes m_aEntries[i] and writes nValue to offset +0x38. Does not break early, updating all matching entries.
 * 
 * Compiler codegen:
 * - MSVC 7.1 (/O2) inlines both IsEmpty() and CExoArrayList::operator[], hoists nValue into ebp outside the loop, and strength-reduces i * 0x3C into induction variable edi (allowing test edi, edi to check i < 0) across all 54 instructions with zero stack frame (ret 0x8).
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
    uint8_t m_pad18[0x20];
    int m_nValue;          // +0x38
}; // size 0x3C

struct CPropertyTable {
    uint8_t m_pad00[0x220];
    CExoArrayList<CPropertyEntry> m_aEntries; // +0x220

    void SetValueByName(const CExoStringObj& sName, int nValue);
};

void CPropertyTable::SetValueByName(const CExoStringObj& sName, int nValue) {
    if (!sName.IsEmpty()) {
        for (int i = 0; i < m_aEntries.m_nNum; ++i) {
            if (m_aEntries[i].m_sName == sName) {
                m_aEntries[i].m_nValue = nValue;
            }
        }
    }
}
