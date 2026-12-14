// Function: je_crt_00478740
// Address:  0x00478740 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:44:24.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478740
/*
 * Notes:
 * CExoVector3Array::operator[](int nIndex) is a bounds-checked array subscript operator for a 12-byte-element BioWare Aurora container (source path ../commoninclude\exobase.h, assertion at line 0x72b / 1835).
 * 
 * Struct layout and parameters:
 * - this (ECX): container header instance.
 *   - +0x00 (int m_nCount): current element count used as the exclusive upper bound.
 *   - +0x04 (int m_nAllocated): allocated capacity.
 *   - +0x08 (Vector3* m_pElements): pointer to contiguous 12-byte element storage.
 * - nIndex ([esp+0x4]): zero-based element index expected in [0, m_nCount).
 * - g_pExoBase (0x0076c588): global engine base pointer; g_pExoBase->m_pExoDebug (+0x08) provides Assert(int nLine, const char* szFile, const char* szMessage) at 0x006531f0.
 * 
 * Algorithm and edge cases:
 * Checks 0 <= nIndex < m_nCount. If out of range, invokes g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", NULL) as a non-fatal diagnostic, then computes and returns a reference to m_pElements[nIndex].
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) preserves nIndex in ESI and this in EDI across the conditional Assert call, then computes the 12-byte stride via lea ecx, [esi+esi*2] and lea eax, [edx+ecx*4] (interleaving pop edi between the two lea instructions) before pop esi; ret 4.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CExoVector3Array {
public:
    int m_nCount;        // +0x00
    int m_nAllocated;    // +0x04
    Vector3* m_pElements; // +0x08

    Vector3& operator[](int nIndex);
};

Vector3& CExoVector3Array::operator[](int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
