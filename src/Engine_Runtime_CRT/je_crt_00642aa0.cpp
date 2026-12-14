// Function: je_crt_00642aa0
// Address:  0x00642aa0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:20:25.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642aa0
/*
 * Notes:
 * Role & Subsystem:
 * SkipToNextLine (VA 0x00642aa0, 51 bytes, __cdecl) is a text/shader-script parsing utility in Engine_Runtime_CRT.cpp (called from renderer parser 0x00647140). Given a null-terminated text buffer, it seeks past the next newline (`\n`) and then skips any leading horizontal/vertical whitespace or non-ASCII signed-negative bytes to position the read pointer at the start of the next meaningful token.
 * 
 * Parameters & Key Struct Offsets:
 * - pText ([esp+0x4], const char*): pointer to the current position in a null-terminated text buffer.
 * - Return value (EAX, char*): pointer to the first non-whitespace, non-negative character following the next `\n` (which may be the terminating `'\0'`), or `nullptr` (0) if no `\n` exists in `pText`.
 * - Callee CRT `strchr` (VA 0x006b4840, __cdecl): searches for `0x0A` (`'\n'`) in `pText`.
 * 
 * Algorithm & Edge Cases:
 * 1. Calls `strchr(pText, '\n')`; if no newline is found, returns `0` immediately.
 * 2. Executes a `do { c = *++pLine; } while (c == '\t' || c == '\n' || c == ' ' || c == '\r' || c < 0);` loop to step past the newline and any subsequent tabs (`0x09`), newlines (`0x0A`), spaces (`0x20`), carriage returns (`0x0D`), or high-bit bytes (`c < 0` with signed `char`).
 * 3. Stops at the first printable ASCII/control byte `>= 0` (including `'\0'`, since `0` fails all five conditions) and returns `pLine`.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC .NET 2003 + `/G7` (Pentium 4 tuning: `add eax, 1` instead of `inc eax`). MSVC keeps `pLine` in EAX throughout, loads `[eax+1]` into CL before incrementing EAX, and emits the five branch checks (`cmp cl, 0x9/0xa/0x20/0xd; test cl, cl; jl`) in exact source order, matching all 21/21 instructions identically.
 */

#include "je_common.h"

char* SkipToNextLine(const char* pText) {
    char* pLine = strchr(pText, '\n');
    if (pLine == 0) {
        return 0;
    }
    char c;
    do {
        c = *++pLine;
    } while (c == '\t' || c == '\n' || c == ' ' || c == '\r' || c < 0);
    return pLine;
}
