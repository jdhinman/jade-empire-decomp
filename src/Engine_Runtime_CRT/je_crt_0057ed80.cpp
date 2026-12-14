// Function: je_crt_0057ed80
// Address:  0x0057ed80 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:49.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ed80
/*
 * Notes:
 * BioWare Aurora Engine container membership predicate `CEntryLookupTable::ContainsEntry(int nKey)` (22 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Checks whether `nKey` exists in the table by calling `FindEntryIndex(nKey)` (`0x0057EC50`, which returns a non-negative slot index on hit or `-1` on miss) and returning `1` if the index is `>= 0`, else `0`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CEntryLookupTable*` instance, passed directly to `FindEntryIndex`.
 * - `nKey` (`[esp+0x4]`): 32-bit key/handle to search for.
 * 
 * Algorithm & Side Effects:
 * 1. Forwards `nKey` to `FindEntryIndex(nKey)` (`0x0057EC50`).
 * 2. Tests the signed return value (`test eax, eax; setge cl`) and moves the normalized 0/1 boolean into `eax`.
 * 3. Cleans 4 bytes of stack arguments (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` compiles `>= 0` on a 32-bit signed return value into the branchless 4-instruction idiom `xor ecx, ecx; test eax, eax; setge cl; mov eax, ecx` (8/8 instructions exact).
 */

class CEntryLookupTable
{
public:
    int FindEntryIndex(int nKey);
    int ContainsEntry(int nKey);
};
int CEntryLookupTable::ContainsEntry(int nKey)
{
    return FindEntryIndex(nKey) >= 0;
}
