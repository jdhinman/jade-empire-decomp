// Function: je_crt_00501e70
// Address:  0x00501e70 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:55:04.496Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501e70
/*
 * Notes:
 * CExoArrayListInt::GetElement38 (VA 0x00501E70, 56 bytes, Engine_Runtime_CRT.cpp) is a bounds-checked element accessor for a BioWare Aurora/Odyssey dynamic array container (`CExoArrayList<T>`) retrieving the 32-bit entry at fixed index 38 (`0x26`, byte offset `0x98`).
 * 
 * Parameters & Layout:
 * - `this` (ECX): Pointer to the `CExoArrayList` instance with `m_nNum` (current element count, `int32_t`) at `+0x04`, `m_nArraySize` at `+0x08`, and `m_pElement` (contiguous array of 4-byte elements) at `+0x0C`.
 * - Global `g_pExoBase` (VA 0x0076C588): Engine base singleton whose `m_pExoDebug` pointer at `+0x08` dispatches runtime assertion diagnostics.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_nNum <= 38` (`cmp DWORD PTR [esi+0x4], 0x26; jg`).
 * 2. When the array contains 38 or fewer elements, invokes `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` (VA 0x006531F0, line `0x72b`), logging an out-of-bounds assertion failure without aborting execution.
 * 3. Dereferences `m_pElement[38]` (`[m_pElement + 0x98]`) and returns the 32-bit value in EAX regardless of whether the assertion fired.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` preserves `this` in `esi` across the conditional `CExoDebug::Assert` call and tail-duplicates the final load/return (`mov ecx/edx, [esi+0xC]; mov eax, [reg+0x98]; pop esi; ret`) into both paths, choosing `ecx` on the post-call fallthrough and `edx` on the fast path.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_nReserved0;
    uint32_t m_nReserved4;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoArrayListInt {
public:
    uint32_t m_nReserved0;
    int32_t m_nNum;
    int32_t m_nArraySize;
    int32_t* m_pElement;

    int32_t GetElement38();
};

int32_t CExoArrayListInt::GetElement38() {
    if (m_nNum <= 0x26) {
        g_pExoBase->m_pExoDebug->Assert(
            0x72b,
            "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
            0);
    }
    return m_pElement[0x26];
}
