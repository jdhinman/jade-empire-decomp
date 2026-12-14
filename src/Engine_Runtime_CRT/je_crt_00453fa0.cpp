// Function: je_crt_00453fa0
// Address:  0x00453fa0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:45:50.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00453fa0
/*
 * Notes:
 * Role & Subsystem:
 * Convenience lookup wrapper (`CBitMaskLookupTable::FindEntry`) in `Engine_Runtime_CRT.cpp` that synthesizes a full-width bitmask from the table's configured bit width at `this + 0x18` and forwards the query to the masked lookup routine `FindEntryWithMask` (`0x00453E50`).
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): pointer to `CBitMaskLookupTable`.
 * - `this + 0x18`: `m_nBitWidth` (`uint32_t`) — active key bit width (1..32) used to derive the mask `0xFFFFFFFFu >> (32 - m_nBitWidth)`.
 * - `nKey` (`[esp+0x4]`, `uint32_t`): lookup key forwarded as the first argument to `FindEntryWithMask`.
 * - `pOutValue` (`[esp+0x8]`, `void*`): output pointer/parameter forwarded as the third argument to `FindEntryWithMask`.
 * - Return (`EAX`, `int32_t`): status/result code returned directly by `FindEntryWithMask`.
 * 
 * Algorithm & Side Effects:
 * Computes `nMask = 0xFFFFFFFFu >> (32 - m_nBitWidth)` into a local `uint32_t`, then invokes `this->FindEntryWithMask(nKey, nMask, pOutValue)` (`0x00453E50`). All table traversal and output writes are performed by `FindEntryWithMask`; this wrapper performs no allocations or state mutations of its own.
 * 
 * Edge Cases & Invariants:
 * Assumes `1 <= m_nBitWidth <= 32`. On x86, `shr eax, cl` masks the shift count modulo 32 (`cl & 31`), so `m_nBitWidth == 0` yields `32 - 0 = 32` (`cl & 31 == 0`) producing `0xFFFFFFFF`, while `m_nBitWidth == 32` yields shift `0` (`0xFFFFFFFF`).
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), assigning `nMask` to a local variable before the call forces the compiler to evaluate `32 - m_nBitWidth` and `or eax, 0xffffffff; shr eax, cl` before pushing `pOutValue`, preserving `this` in `EDX`, pushing `pOutValue`, `nMask`, and `nKey` in right-to-left order, and returning via `ret 0x8` with zero callee-saved registers.
 */

#include "je_common.h"

class CBitMaskLookupTable {
public:
    unsigned char m_aHeader[0x18];
    uint32_t m_nBitWidth;

    int32_t FindEntryWithMask(uint32_t nKey, uint32_t nMask, void* pOutValue);
    int32_t FindEntry(uint32_t nKey, void* pOutValue);
};

int32_t CBitMaskLookupTable::FindEntry(uint32_t nKey, void* pOutValue) {
    uint32_t nMask = 0xFFFFFFFFu >> (32 - m_nBitWidth);
    return FindEntryWithMask(nKey, nMask, pOutValue);
}
