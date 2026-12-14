// Function: je_crt_00472a10
// Address:  0x00472a10 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:07:33.582Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472a10
/*
 * Notes:
 * Role & Subsystem:
 * `CExoLookupTable::LookupValue` (VA 0x00472a10, 38 bytes) in `Engine_Runtime_CRT.cpp`. Wrapper around the 4-argument table lookup routine `CExoLookupTable::FindEntry` (`0x00472810`) that queries an entry by `(nKey1, nKey2)` with default flags `(1, NULL)` and extracts its payload pointer at offset `+0x8`. Called from game logic and runtime systems (`0x00489430`, `0x00495600`, `0x0049da10`, `0x0049eba0`, `0x004e1ef0`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CExoLookupTable*`): Owning lookup table/container passed straight through to `FindEntry`.
 * - `nKey1` (`[esp+0x4]`, `uint32_t`), `nKey2` (`[esp+0x8]`, `uint32_t`): Two-part lookup key forwarded to `FindEntry(nKey1, nKey2, 1, NULL)`.
 * - `CExoLookupEntry + 0x08` (`m_pValue`, `void*`): Payload pointer stored in the returned table entry.
 * - Returns (`eax`, `void*`): `pEntry->m_pValue` when found, or `NULL` if `FindEntry` returns `NULL`.
 * 
 * Algorithm & Side Effects:
 * - Initializes `void* pRes = NULL` and invokes `FindEntry(nKey1, nKey2, 1, pRes)` (`0x00472810`, `__thiscall`, callee cleans 16 bytes).
 * - If `pEntry != NULL`, loads `pRes = pEntry->m_pValue` and returns it; otherwise returns `NULL` (`ret 0x8`).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 8 bytes).
 * - Passing the local `void* pRes = 0` as the 4th argument and returning it on the null branch causes MSVC 7.1 to allocate `pRes` in `esi` (`push esi; xor esi, esi; push esi; ... mov eax, esi; pop esi`), matching all 17 instructions identically.
 */

#include "je_common.h"

struct CExoLookupEntry {
    uint8_t m_pad00[0x8];
    void* m_pValue;
};

class CExoLookupTable {
public:
    CExoLookupEntry* FindEntry(uint32_t nKey1, uint32_t nKey2, int32_t bFlag, void* pExtra);
    void* LookupValue(uint32_t nKey1, uint32_t nKey2);
};

void* CExoLookupTable::LookupValue(uint32_t nKey1, uint32_t nKey2) {
    void* pRes = 0;
    CExoLookupEntry* pEntry = FindEntry(nKey1, nKey2, 1, pRes);
    if (pEntry) {
        pRes = pEntry->m_pValue;
    }
    return pRes;
}
