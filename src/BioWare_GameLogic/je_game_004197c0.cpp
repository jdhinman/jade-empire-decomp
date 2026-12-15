// Function: je_game_004197c0
// Address:  0x004197c0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:12:03.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004197c0
/*
 * Notes:
 * PowInt is the MSVC 7.1 standard library integer exponentiation template instantiation (`std::_Pow_int<int>`) linked into BioWare_GameLogic.cpp, computing `nBase` raised to the integer power `nExponent` via exponentiation by squaring.
 * 
 * Signature & ABI:
 * - Calling convention: __cdecl (2 stack parameters: `int nBase` at `[esp+0x4]`, `int nExponent` at `[esp+0x8]`; returns `int` in EAX; caller cleans stack).
 * 
 * Algorithm & Side Effects:
 * 1. Computes the unsigned magnitude `nAbsExp` of `nExponent` (`eax = nExponent; if (nExponent < 0) neg eax;`) while preserving the original signed `nExponent` in `esi`.
 * 2. Initializes the accumulator `nResult = 1` (`ecx = 1`) and loads `nBase` into `edx`.
 * 3. Loops over the bits of `nAbsExp`: when the low bit is set (`test al, 1`), multiplies `nResult *= nBase` (`imul ecx, edx`); shifts `nAbsExp >>= 1` (`shr eax, 1`) and breaks when zero; otherwise squares `nBase *= nBase` (`mov edi, edx; imul edx, edi`) and repeats.
 * 4. On exit, checks the sign of `nExponent`: if negative, returns `1 / nResult` via signed division (`mov eax, 1; cdq; idiv ecx`); otherwise returns `nResult` directly.
 * 
 * Edge Cases & Codegen:
 * - Pure mathematical helper with no global state or side effects. Note that integer division `1 / nResult` yields `0` for `|nResult| > 1`, `1` for `nResult == 1`, `-1` for `nResult == -1`, and traps on `nBase == 0` with `nExponent < 0`.
 * - Matching the exact Dinkumware `_Pow_int` loop structure (`for (int nResult = 1; ; nBase *= nBase)`) reproduces the `/O2 /G7` register coloring (`mov edi, edx; imul edx, edi`) and single-test `shr eax, 1; je` exit.
 */

#include "je_common.h"

int PowInt(int nBase, int nExponent) {
    unsigned int nAbsExp;
    if (nExponent >= 0) {
        nAbsExp = nExponent;
    } else {
        nAbsExp = -nExponent;
    }
    for (int nResult = 1; ; nBase *= nBase) {
        if ((nAbsExp & 1) != 0) {
            nResult *= nBase;
        }
        if ((nAbsExp >>= 1) == 0) {
            return (nExponent < 0 ? 1 / nResult : nResult);
        }
    }
}
