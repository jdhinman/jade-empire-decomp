// Function: je_game_0040eb80
// Address:  0x0040eb80 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:43.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040eb80
/*
 * Notes:
 * Subsystem & Role:
 * C-string equality predicate AreStringsEqual in BioWare_GameLogic.cpp. Wraps the string comparison routine at 0x005C2930 and converts its three-way comparison result into a 0/1 integer boolean (1 when equal, 0 when unequal).
 * 
 * Parameters & Key Offsets:
 * - szA ([esp+0x04]): const char* first string pointer.
 * - szB ([esp+0x08]): const char* second string pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Forwards (szA, szB) to CompareStringRaw (0x005C2930) using __cdecl calling convention and cleans 8 bytes (add esp, 8).
 * 2. Converts EAX == 0 into 1 (and EAX != 0 into 0) branchlessly via neg eax; sbb eax, eax; add eax, 1.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /G7 tuning emits the branchless neg/sbb/add sequence for (cmp_result == 0), matching all 10 instructions identically.
 */

extern "C" int __cdecl CompareStringRaw(const char* szA, const char* szB);

int __cdecl AreStringsEqual(const char* szA, const char* szB) {
    return CompareStringRaw(szA, szB) == 0;
}
