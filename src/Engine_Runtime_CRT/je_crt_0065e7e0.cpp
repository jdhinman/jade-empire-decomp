// Function: je_crt_0065e7e0
// Address:  0x0065e7e0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:31:30.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e7e0
/*
 * Notes:
 * CResRefTable::GetEntry retrieves a 16-byte `CResRef` (or 16-byte POD value) by index from a contiguous array stored at offset `0x38` on the owning object and returns it by value.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CResRefTable*` instance holding `CResRef* m_pEntries` at offset `0x38`.
 * - Hidden SRET pointer (`[esp+0x4]`): caller-allocated 16-byte destination buffer required by the MSVC x86 ABI for structs larger than 8 bytes returned by value; returned unchanged in `eax`.
 * - `nIndex` (`[esp+0x8]`): zero-based 32-bit element index into `m_pEntries`.
 * 
 * Algorithm & Edge Cases:
 * - Computes `&m_pEntries[nIndex]` via `m_pEntries + (nIndex << 4)` (16-byte element stride).
 * - Performs no bounds checking on `nIndex` and no null check on `m_pEntries`; callers must ensure `nIndex` is within range.
 * - Copies all 16 bytes directly into the hidden SRET buffer and cleans both stack arguments via `ret 0x8`.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` unrolls the 16-byte POD struct copy into four 32-bit `mov` load/store pairs (first three through `esi`, final dword through `ecx`), preserving the SRET pointer in `eax` while addressing the destination via `edx` (`mov edx, eax`).
 */

#include "je_common.h"

class CResRefTable {
public:
    uint8_t m_pad00[0x38];
    CResRef* m_pEntries;

    CResRef GetEntry(int32_t nIndex);
};

CResRef CResRefTable::GetEntry(int32_t nIndex) {
    return m_pEntries[nIndex];
}
