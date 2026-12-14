// Function: je_crt_004a92f0
// Address:  0x004a92f0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:08:18.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a92f0
/*
 * Notes:
 * CExoElementArray::GetElement13() const is a 50-byte __thiscall specialized constant-index accessor (index 13 / 0x0d) on an Aurora dynamic array container (defined in ../commoninclude\exobase.h, line 1835 / 0x72b) in Engine_Runtime_CRT.cpp.
 * 
 * Object Layout (ECX = this):
 * - +0x0: m_nAllocatedSize (array capacity)
 * - +0x4: m_nNumElements (active element count, signed 32-bit int)
 * - +0x8: m_nReserved
 * - +0xc: m_pElements (pointer to contiguous array of 32-bit elements/pointers)
 * - Global state: g_pExoBase (0x0076c588) -> m_pDebug at +0x8 -> CExoDebug::Assert (0x006531f0).
 * 
 * Algorithm & Edge Cases:
 * Checks whether m_nNumElements > 13 (signed comparison). If m_nNumElements <= 13, reports an assertion failure via g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", NULL), then reads and returns m_pElements[13] (byte offset +0x34 from m_pElements) without aborting or returning a fallback value. Called from 0x004f5fe0, which expects at least 14 entries in the array.
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 (/O2 /Oy), this is preserved in ESI across the conditional Assert call, and the 4-instruction epilogue (load m_pElements, load [reg+0x34], pop esi, ret) is tail-duplicated for both control-flow paths, using ECX after the call and EDX on the jg fast path.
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

    uint32_t GetElement13() const;
};

uint32_t CExoElementArray::GetElement13() const {
    if (m_nNumElements <= 13) {
        g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[13];
}
