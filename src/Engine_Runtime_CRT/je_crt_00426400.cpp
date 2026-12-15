// Function: je_crt_00426400
// Address:  0x00426400 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:13:58.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00426400
/*
 * Notes:
 * Role & Subsystem:
 * CExoDynamicArray<CExoResourceRecord>::Allocate(int nSize) is a BioWare Aurora Engine container reallocation template method (originating from commoninclude/exobase.h, lines 0x742 and 0x747) specialized for a 60-byte (0x3c) resource/localization record type in Engine_Runtime_CRT.cpp.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CExoDynamicArray<CExoResourceRecord>* with m_nNum (+0x00), m_nAllocated (+0x04), and m_pElements (+0x08).
 * - nSize ([esp+4], ret 0x4): Requested new array capacity (must be > 0).
 * - Element layout (0x3c bytes): CResRefValue (+0x00, 16 B, by-value operator= returning 16-byte temporary), CExoStringEx (+0x10, 12 B), CExoLocalizedEntry (+0x1c, 20 B: 12-byte CExoStringEx m_sText, int32_t m_nStrRef at +0x0c, int32_t m_nFlags at +0x10), uint16_t m_nType (+0x30, followed by 2 bytes natural alignment padding), uint32_t m_nDataOffset (+0x34), and uint32_t m_nDataSize (+0x38).
 * 
 * Algorithm & Side Effects:
 * 1. Asserts nSize > 0 via g_pExoBase->m_pExoDebug->Assert(0x742, "...exobase.h", 0).
 * 2. Saves old m_pElements, updates m_nAllocated = nSize, and allocates a new array via operator new[] + __ehvec_ctor (storing element count cookie at ptr - 4).
 * 3. Asserts m_pElements != NULL at line 0x747.
 * 4. Copies min(m_nAllocated, m_nNum) elements from the old buffer to the new buffer using element assignment.
 * 5. If pOldElements != NULL, runs __ehvec_dtor and frees pOldElements - 4 via operator delete[].
 * 
 * Compiler & Codegen Notes:
 * The 24-byte local frame holds the 16-byte hidden return buffer for CResRefValue::operator= plus spilled loop state. Defining CExoLocalizedEntry::operator= to copy m_nStrRef before m_sText and leaving +0x32 as natural compiler padding (rather than an explicit field) reproduces the exact instruction order and register allocation under MSVC 7.1 /O2 /EHsc.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CResRefValue {
    char m_resRef[16];
    CResRefValue operator=(const CResRefValue& rhs);
};

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx& operator=(const CExoStringEx& rhs);
};

struct CExoLocalizedEntry {
    CExoStringEx m_sText;
    int32_t m_nStrRef;
    int32_t m_nFlags;

    CExoLocalizedEntry& operator=(const CExoLocalizedEntry& rhs) {
        m_nStrRef = rhs.m_nStrRef;
        m_sText = rhs.m_sText;
        m_nFlags = rhs.m_nFlags;
        return *this;
    }
};

struct CExoResourceRecord {
    CResRefValue m_resRef;
    CExoStringEx m_sName;
    CExoLocalizedEntry m_locEntry;
    uint16_t m_nType;
    uint32_t m_nDataOffset;
    uint32_t m_nDataSize;

    CExoResourceRecord();
    ~CExoResourceRecord();
};

template <class T>
class CExoDynamicArray {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize) {
        if (nSize <= 0) {
            g_pExoBase->m_pExoDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }

        T* pOldElements = m_pElements;
        m_nAllocated = nSize;
        m_pElements = new T[nSize];

        if (!m_pElements) {
            g_pExoBase->m_pExoDebug->Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }

        int nCopyCount = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum;
        for (int i = 0; i < nCopyCount; i++) {
            m_pElements[i] = pOldElements[i];
        }

        if (pOldElements) {
            delete[] pOldElements;
        }
    }
};

template void CExoDynamicArray<CExoResourceRecord>::Allocate(int nSize);
