// Function: je_crt_004404f0
// Address:  0x004404f0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:07:22.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004404f0
/*
 * Notes:
 * CExoElementArray::GetElement18() const is a 50-byte __thiscall specialized constant-index accessor (index 18 / 0x12) on an Aurora dynamic array container (from ../commoninclude\exobase.h, line 1835 / 0x72b) in Engine_Runtime_CRT.cpp.
 * 
 * Object Layout (ECX = this):
 * - +0x0: m_nAllocatedSize (array capacity)
 * - +0x4: m_nNumElements (active element count, signed 32-bit int)
 * - +0x8: m_nReserved
 * - +0xc: m_pElements (pointer to contiguous array of 32-bit elements/pointers)
 * - Global state: g_pExoBase (0x0076c588) -> m_pDebug at +0x8 -> CExoDebug::Assert (0x006531f0).
 * 
 * Algorithm & Edge Cases:
 * Verifies that m_nNumElements > 18 (signed comparison). If m_nNumElements <= 18, invokes g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", NULL) to report an out-of-bounds access, then proceeds to read and return m_pElements[18] (byte offset +0x48 from m_pElements) without aborting or returning a fallback sentinel. Callers (e.g., 0x00441050, 0x004437b0, 0x0054bec0) rely on the container having at least 19 entries populated.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), this is saved in ESI across the conditional Assert call, and the 4-instruction return sequence (load m_pElements, load [reg+0x48], pop esi, ret) is tail-duplicated for both paths, using ECX on the fallthrough path and EDX on the jg fast path.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoElementArray {
public:
    int m_nAllocatedSize;
    int m_nNumElements;
    int m_nReserved;
    uint32_t* m_pElements;

    uint32_t GetElement18() const;
};

uint32_t CExoElementArray::GetElement18() const {
    if (m_nNumElements <= 18) {
        g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[18];
}
