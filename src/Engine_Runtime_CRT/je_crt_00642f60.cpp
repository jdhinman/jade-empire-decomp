// Function: je_crt_00642f60
// Address:  0x00642f60 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:17:48.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642f60
/*
 * Notes:
 * STL `std::fill<uint32_t*, uint32_t>` instantiation (`FillDwordRange`, VA `0x00642f60`, 30 bytes) in the engine runtime CRT/STL layer.
 * 
 * Parameters and calling convention:
 * - Uses `__cdecl` with `[esp+0x4]` = `uint32_t* pFirst`, `[esp+0x8]` = `uint32_t* pLast`, and `[esp+0xc]` = `const uint32_t& rValue`, returning `void` with zero local stack frame.
 * 
 * Algorithm and side effects:
 * 1. Loads `pFirst` into `eax` and `pLast` into `ecx`, returning immediately if `pFirst == pLast`.
 * 2. Loads `&rValue` into `edx`, shrink-wraps `push esi`, and loops over `[pFirst, pLast)`, reading `*(&rValue)` into `esi`, storing `esi` to `*pFirst`, and advancing `pFirst` by 4 bytes until `pFirst == pLast`.
 * 3. Restores `esi` and returns.
 * 
 * Edge cases and codegen notes:
 * - Handles empty ranges (`pFirst == pLast`) without dereferencing `pFirst` or `rValue` and without pushing `esi`.
 * - Because `rValue` is passed by `const uint32_t&` and may alias an element inside `[pFirst, pLast)`, MSVC 7.1 reloads `[edx]` on every loop iteration rather than hoisting it out of the loop; matches 13/13 instructions with `stack_delta == 0`.
 */

#include "je_common.h"

void __cdecl FillDwordRange(uint32_t* pFirst, uint32_t* pLast, const uint32_t& rValue) {
    for (; pFirst != pLast; ++pFirst) {
        *pFirst = rValue;
    }
}
