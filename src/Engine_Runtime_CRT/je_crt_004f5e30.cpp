// Function: je_crt_004f5e30
// Address:  0x004f5e30 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:08:39.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f5e30
/*
 * Notes:
 * Function Role & Subsystem:
 * CAttributeArray::GetTenthElement is a fixed-index bounds-checked accessor on a BioWare Aurora `CExoArrayList`-layout container (`m_nNumElements` at `+0x4`, `m_pElements` at `+0xC`) that retrieves element index 10 (`offset +0x28`) after asserting via `CExoDebug::Assert` that the array contains more than 10 elements.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 0 stack args): Pointer to the `CAttributeArray` (`CExoArrayList<uint32_t>`-compatible) object.
 * - `m_nNumElements` (`this + 0x4`, `int32_t`): Signed count of elements currently stored in the array.
 * - `m_pElements` (`this + 0xC`, `uint32_t*`): Pointer to the contiguous array of 32-bit elements; element 10 is at byte offset `+0x28`.
 * - Global `g_pExoBase` (`0x76c588`): Pointer to `CExoBase`; offset `+0x8` holds `m_pcExoDebug` (`CExoDebug*`).
 * - Returns `uint32_t` in `eax`: Value of `m_pElements[10]`.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `this->m_nNumElements` against `10` (`0xA`).
 * 2. If `m_nNumElements <= 10`, invokes `g_pExoBase->m_pcExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0)` (line 1835 of `exobase.h`).
 * 3. Loads `this->m_pElements` and returns `m_pElements[10]` (`[ptr + 0x28]`).
 * 
 * Edge Cases & Invariants:
 * In release builds where `CExoDebug::Assert` logs and returns instead of halting, `m_pElements[10]` is still dereferenced; callers must guarantee at least 11 allocated elements.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, plain `ret`). Preserves `this` in `esi`, emits `cmp DWORD PTR [esi+0x4], 0xa; jg`, and tail-duplicates the short epilogue (`mov reg, [esi+0xc]; mov eax, [reg+0x28]; pop esi; ret`) across the post-assert fallthrough (`ecx`) and fast path (`edx`).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CAttributeArray {
public:
    unsigned char m_pad00[0x4];
    int32_t m_nNumElements;
    unsigned char m_pad08[0x4];
    uint32_t* m_pElements;

    uint32_t GetTenthElement();
};

uint32_t CAttributeArray::GetTenthElement() {
    if (m_nNumElements <= 10) {
        g_pExoBase->m_pcExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[10];
}
