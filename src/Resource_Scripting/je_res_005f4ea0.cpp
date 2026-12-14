// Function: je_res_005f4ea0
// Address:  0x005f4ea0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:20:30.189Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f4ea0
/*
 * Notes:
 * IsSupportedResourceVersion (0x005f4ea0, Resource_Scripting.cpp) validates whether a pair of integer version or format identifiers matches the exact expected tuple (2, 3), returning 1 on match and 0 otherwise.
 * 
 * Parameters and Calling Convention:
 * - __cdecl free function taking two int parameters: nMajorVersion ([esp+0x4]) and nMinorVersion ([esp+0x8]), returning int (boolean 1 or 0) in EAX.
 * 
 * Algorithm and Edge Cases:
 * 1. Compares nMajorVersion against 2; if unequal, jumps to the false return path.
 * 2. Compares nMinorVersion against 3; if unequal, jumps to the false return path.
 * 3. Returns 1 when both match, or 0 via xor eax, eax otherwise. No global state or memory is modified.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits a frameless 8-instruction predicate (23 bytes) comparing both stack parameters directly against imm8 constants (cmp DWORD PTR [esp+0x4], 2 / jne / cmp DWORD PTR [esp+0x8], 3 / jne) with separate return-1 and xor eax, eax / return-0 exits.
 */

#include "je_common.h"

int IsSupportedResourceVersion(int nMajorVersion, int nMinorVersion) {
    if (nMajorVersion == 2 && nMinorVersion == 3) {
        return 1;
    }
    return 0;
}
