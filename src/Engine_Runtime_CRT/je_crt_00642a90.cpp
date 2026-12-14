// Function: je_crt_00642a90
// Address:  0x00642a90 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:52.887Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642a90
/*
 * Notes:
 * CResTypeHelper::IsExtendedType tests whether a 16-bit Aurora resource type ID falls in the extended resource range (>= 0x3000).
 * 
 * Parameters and key fields:
 * - this (ecx): unused __thiscall receiver pointer.
 * - nResType ([esp+0x04]): unsigned 16-bit resource type identifier.
 * 
 * Algorithm and side effects:
 * Compares the 16-bit stack argument against 0x3000 and converts the carry flag into a branchless boolean result (1 if nResType >= 0x3000, 0 otherwise) via sbb eax,eax; add eax,1. Pure read-only predicate with no side effects.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to four instructions (cmp WORD PTR [esp+4],0x3000; sbb eax,eax; add eax,1; ret 4), totaling 15 bytes.
 */

struct CResTypeHelper {
    int IsExtendedType(unsigned short nResType);
};

int CResTypeHelper::IsExtendedType(unsigned short nResType) {
    return nResType >= 0x3000;
}
