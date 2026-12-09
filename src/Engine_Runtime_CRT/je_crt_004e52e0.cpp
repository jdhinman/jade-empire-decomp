// Function: je_crt_004e52e0
// Address:  0x004e52e0 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:31:07.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e52e0
/*
 * Notes:
 * CQuestEntry::operator= (0x004e52e0, 180 B) is a __thiscall copy-assignment operator invoked by container and cloning helpers (0x004e53a0, 0x004e5460, 0x004e55e0) that deep-copies a 0x5C-byte game record containing scalar fields, an embedded CExoResRef, a CExoString, and a dynamic CExoArrayList.
 * 
 * Parameters and layout:
 * - this (ecx): destination CQuestEntry*; rhs (arg0): const CQuestEntry& source (returns *this in eax, ret 0x4).
 * - Scalar uint32_t fields copied directly at +0x04..+0x10, +0x30..+0x34, +0x3C then +0x38, +0x40, and +0x50..+0x58.
 * - Embedded CExoResRef at +0x14 (16 bytes, assigned via CExoResRef::operator= at 0x00655020, which returns CExoResRef by value).
 * - Embedded CExoString at +0x24 (assigned via CExoString::operator= at 0x00653700).
 * - Embedded CExoArrayList m_aSubEntries at +0x44 (m_nNum +0x44, m_nArraySize +0x48, m_pElement +0x4C).
 * 
 * Algorithm and edge cases:
 * - Copies scalar fields, resref, and string, then clears m_aSubEntries (zeroes m_nNum, frees m_pElement via operator delete 0x006b2306 if non-null, zeroes m_pElement and m_nArraySize, zeroes m_nNum) and delegates element copying to CopyFrom (0x004e51f0).
 * 
 * Compiler codegen:
 * - Because CExoResRef::operator= returns a 16-byte struct by value, MSVC 7.1 (/O2) allocates a 0x10-byte hidden sret stack frame; explicit field ordering (+0x3C before +0x38) and Free() inlining match all 61 instructions.
 */

#include "je_common.h"

struct CExoResRef {
    char m_resRef[16];

    CExoResRef operator=(const CExoResRef& rhs);
};

struct CExoStringObj {
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringObj& operator=(const CExoStringObj& rhs);
};

struct CIntArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    int* m_pElement;  // +0x08

    void Free() {
        if (m_pElement != 0) {
            delete[] m_pElement;
            m_pElement = 0;
            m_nArraySize = 0;
        }
        m_nNum = 0;
    }

    void CopyFrom(const CIntArrayList& rhs);
};

struct CQuestEntry {
    uint32_t m_nVtableOrPad;    // +0x00
    uint32_t m_nField04;        // +0x04
    uint32_t m_nField08;        // +0x08
    uint32_t m_nField0C;        // +0x0C
    uint32_t m_nField10;        // +0x10
    CExoResRef m_resRef;        // +0x14
    CExoStringObj m_sLabel;     // +0x24
    uint32_t m_nPad2C;          // +0x2C
    uint32_t m_nField30;        // +0x30
    uint32_t m_nField34;        // +0x34
    uint32_t m_nField38;        // +0x38
    uint32_t m_nField3C;        // +0x3C
    uint32_t m_nField40;        // +0x40
    CIntArrayList m_aSubEntries;// +0x44
    uint32_t m_nField50;        // +0x50
    uint32_t m_nField54;        // +0x54
    uint32_t m_nField58;        // +0x58

    CQuestEntry& operator=(const CQuestEntry& rhs);
};

CQuestEntry& CQuestEntry::operator=(const CQuestEntry& rhs) {
    m_nField04 = rhs.m_nField04;
    m_nField08 = rhs.m_nField08;
    m_nField0C = rhs.m_nField0C;
    m_nField10 = rhs.m_nField10;
    m_resRef = rhs.m_resRef;
    m_sLabel = rhs.m_sLabel;
    m_nField30 = rhs.m_nField30;
    m_nField34 = rhs.m_nField34;
    m_nField3C = rhs.m_nField3C;
    m_nField38 = rhs.m_nField38;
    m_nField40 = rhs.m_nField40;
    m_nField50 = rhs.m_nField50;
    m_nField54 = rhs.m_nField54;
    m_nField58 = rhs.m_nField58;
    m_aSubEntries.m_nNum = 0;
    m_aSubEntries.Free();
    m_aSubEntries.CopyFrom(rhs.m_aSubEntries);
    return *this;
}
