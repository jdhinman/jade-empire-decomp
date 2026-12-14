// Function: je_crt_00458520
// Address:  0x00458520 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:07:35.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458520
/*
 * Notes:
 * Function Role & Subsystem:
 * CAttributeArray::GetTwelfthElement is a fixed-index bounds-checked accessor on a BioWare Aurora `CExoArrayList`-layout container (`m_nNumElements` at `+0x4`, `m_pElements` at `+0xC`) that retrieves element index 12 (`offset +0x30`) after asserting via `CExoDebug::Assert` that the array contains more than 12 elements.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 0 stack args): Pointer to the `CAttributeArray` (`CExoArrayList<uint32_t>`-compatible) object.
 * - `m_nNumElements` (`this + 0x4`, `int32_t`): Signed count of elements currently stored in the array.
 * - `m_pElements` (`this + 0xC`, `uint32_t*`): Pointer to the contiguous array of 32-bit elements; element 12 is at byte offset `+0x30`.
 * - Global `g_pExoBase` (`0x76c588`): Pointer to `CExoBase`; offset `+0x8` holds `m_pcExoDebug` (`CExoDebug*`).
 * - Returns `uint32_t` in `eax`: Value of `m_pElements[12]`.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `this->m_nNumElements` against `12` (`0xC`).
 * 2. If `m_nNumElements <= 12`, invokes `g_pExoBase->m_pcExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0)` (line 1835 of `exobase.h`).
 * 3. Loads `this->m_pElements` and returns `m_pElements[12]` (`[ptr + 0x30]`).
 * 
 * Edge Cases & Invariants:
 * In release builds where `CExoDebug::Assert` returns rather than terminating, the function still dereferences `m_pElements[12]` unconditionally; callers are expected to ensure the array has at least 13 elements.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, plain `ret`). Saves `this` in `esi`, checks `cmp DWORD PTR [esi+0x4], 0xc; jg`, and tail-duplicates the short epilogue (`mov reg, [esi+0xc]; mov eax, [reg+0x30]; pop esi; ret`) across both the post-assert fallthrough (using `ecx`) and the fast path (using `edx`).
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

    uint32_t GetTwelfthElement();
};

uint32_t CAttributeArray::GetTwelfthElement() {
    if (m_nNumElements <= 12) {
        g_pExoBase->m_pcExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[12];
}
