// Function: je_crt_00520640
// Address:  0x00520640 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:12:45.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520640
/*
 * Notes:
 * CExoArrayList<SControlEntry>::Allocate (0x00520640, 212 B) resizes a BioWare Aurora dynamic array template instantiation for a 16-byte element struct, preserving up to min(m_nArraySize, m_nNum) existing entries and freeing the previous backing buffer.
 * 
 * Parameters & Layout:
 * - this (CExoArrayListControl*): BioWare exobase.h layout with int m_nNum (+0x00), int m_nArraySize (+0x04), and SControlEntry* m_pElement (+0x08).
 * - nSize (int): requested new capacity in elements (callee-cleaned ret 0x4).
 * - SControlEntry (16 bytes): four 32-bit fields default-initialized to zero in reverse order (+0x0C, +0x08, +0x04, +0x00).
 * - Global g_pExoBase (0x0076c588): accesses CExoDebug* m_pDebug (+0x08) -> Assert(line, file, msg) (0x006531f0).
 * 
 * Algorithm & Side Effects:
 * 1. Asserts nSize > 0 at "../commoninclude\\exobase.h" line 0x742 (1858).
 * 2. Saves old buffer pointer pOld = m_pElement, sets m_nArraySize = nSize, and allocates new SControlEntry[nSize] via operator new (0x006b27aa), running the inlined zero-initializing constructor over all nSize elements.
 * 3. Asserts m_pElement != nullptr at "../commoninclude\\exobase.h" line 0x747 (1863).
 * 4. Computes nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum and copies nCopy 16-byte entries from pOld into m_pElement.
 * 5. Frees pOld via delete[] (0x006b2306) when non-null.
 * 
 * Codegen Notes:
 * - Writing the ternary min expression (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum and reverse-order zero constructor matches all 81 instructions byte-for-byte with zero stack frame.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct SControlEntry {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;

    SControlEntry() {
        m_nField0C = 0;
        m_nField08 = 0;
        m_nField04 = 0;
        m_nField00 = 0;
    }
};

class CExoArrayListControl {
public:
    int m_nNum;                  // +0x00
    int m_nArraySize;            // +0x04
    SControlEntry* m_pElement;   // +0x08

    void Allocate(int nSize);
};

void CExoArrayListControl::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    SControlEntry* pOld = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new SControlEntry[nSize];
    if (m_pElement == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopy; i++) {
        m_pElement[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}
