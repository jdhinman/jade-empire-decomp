// Function: je_crt_00642f80
// Address:  0x00642f80 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:36:26.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642f80
/*
 * Notes:
 * Subsystem & Role:
 * STL-style 32-bit range copy helper (`CopyUInt32Range`, corresponding to MSVC 7.1 `std::copy<const unsigned int*, unsigned int*>`, adjacent to `HD0:fonts\`) in `Engine_Runtime_CRT.cpp` that copies contiguous 32-bit elements from `[pFirst, pLast)` into `pDest` and returns the advanced destination pointer.
 * 
 * Parameters & ABI:
 * Uses `__cdecl` calling convention (caller cleans 3 stack parameters, plain `ret`), returning `unsigned int*` in `EAX`:
 * - `pFirst` (`[esp+0x4]`): start pointer of source range.
 * - `pLast` (`[esp+0x8]`): exclusive end pointer of source range.
 * - `pDest` (`[esp+0xc]`): destination buffer pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pFirst` into `ECX`, `pLast` into `EDX`, and `pDest` into `EAX`.
 * 2. Compares `pFirst == pLast`; if empty, returns `pDest` (`EAX`) immediately.
 * 3. Saves `ESI` and loops while `pFirst != pLast`: copies `*pDest = *pFirst` via `ESI`, increments both `ECX` and `EAX` by `4`.
 * 4. Restores `ESI` and returns the final `pDest` pointer in `EAX`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, `for (; pFirst != pLast; ++pFirst, ++pDest) *pDest = *pFirst; return pDest;` compiles to this exact 14-instruction, 33-byte function with zero stack delta.
 */

unsigned int* __cdecl CopyUInt32Range(const unsigned int* pFirst, const unsigned int* pLast, unsigned int* pDest) {
    for (; pFirst != pLast; ++pFirst, ++pDest) {
        *pDest = *pFirst;
    }
    return pDest;
}
