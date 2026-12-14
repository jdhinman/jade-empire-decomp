// Function: je_crt_006435a0
// Address:  0x006435a0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:26:19.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006435a0
/*
 * Notes:
 * Subsystem & Role:
 * STL-style 32-bit array fill helper (`FillUInt32Array`, corresponding to MSVC 7.1 `std::fill_n<unsigned int*, size_t, unsigned int>` / `std::_Uninit_fill_n`) in `Engine_Runtime_CRT.cpp` that writes a referenced 32-bit value across `nCount` contiguous slots starting at `pDest`.
 * 
 * Parameters & ABI:
 * Uses `__cdecl` calling convention (caller cleans 3 stack parameters, plain `ret`):
 * - `pDest` (`[esp+0x4]`): destination pointer to `unsigned int` buffer.
 * - `nCount` (`[esp+0x8]`): unsigned element count (`0` performs no writes).
 * - `rValue` (`[esp+0xc]`): `const unsigned int&` pointer to the source value.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nCount` into `ECX` and tests `nCount <= 0` (`test ecx, ecx; jbe ret`).
 * 2. Loads `rValue` pointer into `EDX` and `pDest` into `EAX`, preserving `ESI`.
 * 3. Loops `nCount` times: loads `ESI = *rValue`, stores `*pDest = ESI`, advances `pDest += 4`, and decrements `ECX` (`sub ecx, 1; jne`).
 * 4. Restores `ESI` and returns.
 * 
 * Compiler Codegen Notes:
 * Passing `rValue` as `const unsigned int&` prevents aliasing-unsafe load hoisting, forcing MSVC 7.1 `/O2 /Oy` to reload `mov esi, DWORD PTR [edx]` inside the loop and emit `test ecx, ecx; jbe` + `sub ecx, 1; jne` for this exact 13-instruction, 31-byte match with zero stack delta.
 */

void __cdecl FillUInt32Array(unsigned int* pDest, unsigned int nCount, const unsigned int& rValue) {
    for (; 0 < nCount; --nCount, ++pDest) {
        *pDest = rValue;
    }
}
