// Function: je_crt_0040ab00
// Address:  0x0040ab00 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:05:48.233Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040ab00
/*
 * Notes:
 * CExoIntArray::GetFourthElement (Engine_Runtime_CRT.cpp) is a __thiscall checked accessor that retrieves index 3 (offset +0x0C) from an array of 32-bit values after asserting that the container holds more than 3 elements via BioWare's CExoDebug::Assert facility.
 * 
 * Struct layout and globals (this in ECX):
 * - +0x04: int m_nCount — current element count; asserted to be > 3 before reading index 3.
 * - +0x0C: int* m_pElements — pointer to the backing array of 32-bit elements.
 * - g_pExoBase: global pointer to CExoBase, whose +0x08 field holds CExoDebug* m_pExoDebug.
 * 
 * Parameters and behavior:
 * - Takes no stack arguments (plain ret) and returns the 32-bit element m_pElements[3] in EAX.
 * - Checks m_nCount <= 3; if so, invokes g_pExoBase->m_pExoDebug->Assert(1835, "../commoninclude\\exobase.h", NULL) (line 0x72B).
 * - Regardless of whether the assertion fires, dereferences m_pElements[3] and returns its value (no early fallback or clamping).
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Preserves this in ESI across the conditional CExoDebug::Assert call.
 * - Tail-duplicates the 4-instruction return sequence (loading m_pElements into ECX on the slow path and EDX on the fast path, reading [reg+0x0C] into EAX, popping ESI, and returning) to eliminate a branch jump.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoIntArray {
public:
    unsigned char m_pad00[0x4];
    int m_nCount;
    unsigned char m_pad08[0x4];
    int* m_pElements;

    int GetFourthElement();
};

int CExoIntArray::GetFourthElement()
{
    if (m_nCount <= 3) {
        g_pExoBase->m_pExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[3];
}
