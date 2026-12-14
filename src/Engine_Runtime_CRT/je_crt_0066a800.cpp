// Function: je_crt_0066a800
// Address:  0x0066a800 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:25:35.995Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066a800
/*
 * Notes:
 * CExoArrayListInt32::operator[] (Engine_Runtime_CRT.cpp) is an out-of-line instantiation of BioWare Aurora's core dynamic array subscript operator `CExoArrayList<T>::operator[](int32_t)` for 4-byte elements (such as int32_t handles or pointers), invoked from the audio subsystem. It performs a debug/release assertion check against the active element count before returning a mutable reference to the requested element.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CExoArrayList instance.
 * - `nIndex` (stack +0x4, int32_t): zero-based element index.
 * - `m_nNum` (+0x0, int32_t): current number of valid elements in the array.
 * - `m_nArraySize` (+0x4, int32_t): allocated element capacity.
 * - `m_pElements` (+0x8, int32_t*): heap-allocated contiguous backing buffer.
 * - `g_pExoBase` (global singleton): provides `m_pcExoDebug` at `+0x8`, whose `Assert(nLine, sFile, sMessage)` method logs/handles assertion failures.
 * 
 * Algorithm & Edge Cases:
 * - Checks `nIndex < 0 || nIndex >= m_nNum`.
 * - If out of bounds, invokes `g_pExoBase->m_pcExoDebug->Assert(1835, "..\\commoninclude\\exobase.h", NULL)` (line 0x72b).
 * - Unconditionally computes and returns `&m_pElements[nIndex]` after the check (does not clamp or return a sentinel, so out-of-bounds callers after a non-fatal assert would still index `m_pElements[nIndex]`).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) preserves `this` in `esi` and `nIndex` in `edi` across the conditional `CExoDebug::Assert` call, tests `nIndex < 0` with `test edi, edi; jl` and `nIndex < m_nNum` with `cmp edi, [esi]; jl`, then computes the reference address with `mov ecx, [esi+0x8]; lea eax, [ecx+edi*4]`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad000[0x8];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoArrayListInt32 {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    int32_t* m_pElements;

    int32_t& operator[](int32_t nIndex);
};

int32_t& CExoArrayListInt32::operator[](int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pcExoDebug->Assert(1835, "..\\commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
