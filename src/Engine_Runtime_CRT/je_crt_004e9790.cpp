// Function: je_crt_004e9790
// Address:  0x004e9790 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:50:42.593Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9790
/*
 * Notes:
 * CExoIndexedArray::GetElement (0x004e9790, Engine_Runtime_CRT.cpp, originally inline in exobase.h:1835) is a 64-byte __thiscall bounds-checked array element accessor.
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CExoIndexedArray` with signed element count `m_nNumElements` at offset `+0x20` and element pointer array `m_pElements` (`void**`) at offset `+0x28`.
 * - Takes one stack argument `int nIndex` at `[esp+0x4]`, cleaned by the callee via `ret 0x4`.
 * - Global `g_pExoBase` (0x0076c588) holds `CExoDebug* m_pExoDebug` at offset `+0x8`, whose `Assert(int nLine, const char* szFile, const char* szMessage)` resides at 0x006531f0.
 * 
 * Algorithm & Edge Cases:
 * - Checks `nIndex < 0 || nIndex >= m_nNumElements`. If out of bounds, invokes `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)`.
 * - Unconditionally reads and returns `m_pElements[nIndex]` in EAX.
 * 
 * Codegen Notes:
 * - A single `return m_pElements[nIndex];` after the `if` causes MSVC 7.1 `/O2` to tail-duplicate the 5-instruction epilogue (`mov reg, [esi+0x28]; mov eax, [reg+edi*4]; pop edi; pop esi; ret 0x4`) for both the post-assert fallthrough and the in-bounds branch, keeping `stack_delta == 0`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug; // +0x8
};

extern CExoBase* g_pExoBase;

class CExoIndexedArray {
public:
    unsigned char m_pad00[0x20];
    int m_nNumElements;  // +0x20
    uint32_t m_nReserved24;
    void** m_pElements;  // +0x28

    void* GetElement(int nIndex);
};

void* CExoIndexedArray::GetElement(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_nNumElements) {
        g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
