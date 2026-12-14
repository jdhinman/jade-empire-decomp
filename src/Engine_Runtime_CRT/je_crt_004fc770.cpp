// Function: je_crt_004fc770
// Address:  0x004fc770 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:48:36.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc770
/*
 * Notes:
 * CResourceRegistry::HasEntry (VA 0x004fc770, 29 bytes) is a `__thiscall` membership predicate in `Engine_Runtime_CRT.cpp` that queries `FindEntry(0, nKey)` (0x004fc6b0) starting from index 0 and converts the resulting pointer/handle into a 32-bit boolean (`1` if found, `0` otherwise).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the registry/container instance, forwarded directly in `ecx` to `FindEntry`.
 * - `nKey` (`[esp+0x4]`, `int`): 32-bit lookup key to search for.
 * 
 * Algorithm and Side Effects:
 * 1. Saves `esi`, zeroes `esi` (`xor esi, esi`), pushes `nKey` and `0` (`esi`), and invokes `FindEntry(0, nKey)` (0x004fc6b0).
 * 2. Tests the returned `eax` against zero (`test eax, eax`).
 * 3. Loads `eax = 1` and, if `FindEntry` returned NULL (`je` fallthrough), overwrites `eax = esi` (`0`) before popping `esi` and returning via `ret 0x4`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, holding `0` in callee-saved `esi` lets the compiler reuse `esi` both for the `0` argument pushed to `FindEntry` and for the false return value (`mov eax, esi`), compiling to 12 compact instructions.
 */

class CResourceRegistry {
public:
    void* FindEntry(int nStartIndex, int nKey);
    int HasEntry(int nKey);
};

int CResourceRegistry::HasEntry(int nKey) {
    int nResult = 0;
    if (FindEntry(0, nKey) != 0) {
        nResult = 1;
    }
    return nResult;
}
