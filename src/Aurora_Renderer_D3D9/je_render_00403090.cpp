// Function: je_render_00403090
// Address:  0x00403090 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:26:30.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403090
/*
 * Notes:
 * CAuroraRenderEntryList::QueryCurrentEntry performs a bounds-checked virtual dispatch on the currently selected renderer entry in an array of 196-byte (`0xC4`) polymorphic objects.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CAuroraRenderEntryList*` holding `CAuroraRenderEntry* m_pEntries` at `0x00`, `int32_t m_nEntryCount` at `0x04`, and `int32_t m_nCurrentIndex` at `0x08`.
 * - `pOutValue` (`[esp+0x4]`, callee-cleaned `ret 0x4`): output pointer populated by the active entry's virtual query method, or zeroed on an out-of-range index.
 * - `CAuroraRenderEntry` (size `0xC4` / 196 bytes): polymorphic class with vtable slot 4 (offset `0x10`) implementing `QueryValue(uint32_t* pOutValue)`.
 * 
 * Algorithm & Edge Cases:
 * - Checks `m_nCurrentIndex >= 0 && m_nCurrentIndex < m_nEntryCount` using signed comparisons (`test eax, eax; jl` and `cmp eax, [ecx+0x4]; jge`).
 * - When valid, computes `&m_pEntries[m_nCurrentIndex]` and tail-calls virtual slot 4 (`jmp DWORD PTR [edx+0x10]`), forwarding `pOutValue` directly on the caller's stack frame.
 * - When `m_nCurrentIndex` is negative or `>= m_nEntryCount`, writes `0` to `*pOutValue` and returns `0`.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` strength-reduces the `0xC4` (196 = 49 * 4) element stride into `lea edx, [eax+eax*2]` (*3), `shl edx, 4` (*48), `add edx, eax` (*49), and `lea ecx, [eax+edx*4]`, then optimizes the virtual call in return position into an indirect tail jump (`jmp DWORD PTR [edx+0x10]`).
 */

#include "je_common.h"

class CAuroraRenderEntry {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual uint32_t QueryValue(uint32_t* pOutValue) = 0;

    uint8_t m_pad04[0xC0];
};

class CAuroraRenderEntryList {
public:
    CAuroraRenderEntry* m_pEntries;
    int32_t m_nEntryCount;
    int32_t m_nCurrentIndex;

    uint32_t QueryCurrentEntry(uint32_t* pOutValue);
};

uint32_t CAuroraRenderEntryList::QueryCurrentEntry(uint32_t* pOutValue) {
    if (m_nCurrentIndex >= 0 && m_nCurrentIndex < m_nEntryCount) {
        return m_pEntries[m_nCurrentIndex].QueryValue(pOutValue);
    }
    *pOutValue = 0;
    return 0;
}
