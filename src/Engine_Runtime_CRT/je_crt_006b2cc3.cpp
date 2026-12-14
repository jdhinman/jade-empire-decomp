// Function: je_crt_006b2cc3
// Address:  0x006b2cc3 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:34:27.045Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006b2cc3
/*
 * Notes:
 * Role & Subsystem:
 * Single-threaded Microsoft C Runtime (LIBC) `rand()` pseudo-random number generator linked into Engine_Runtime_CRT.cpp (VA 0x006B2CC3, 35 bytes). Used throughout core runtime, animation, gameplay, and UI systems to generate deterministic 15-bit pseudo-random integers.
 * 
 * Parameters & State:
 * Uses the `__cdecl` calling convention with no parameters and returns `int` in `EAX`. Operates on the process-wide 32-bit LCG state `g_nCrtRandSeed` stored at VA `0x00769E00` (initialized to `1` in `.data`), with `g_nCrtRandSeedHigh` aliasing its upper 16-bit word at VA `0x00769E02`.
 * 
 * Algorithm & Side Effects:
 * Updates the 32-bit seed in place using the classic MSVC linear congruential generator formula:
 *   `seed = seed * 214013 + 2531011` (`0x343FD` multiplier, `0x269EC3` increment, wrapping modulo 2^32).
 * After storing the new 32-bit state to `0x00769E00`, the function reads bits 16..31 from `0x00769E02` and masks with `0x7FFF` (`RAND_MAX = 32767`), returning a value in `[0, 32767]`.
 * 
 * Edge Cases & Invariants:
 * Because this is the single-threaded CRT implementation, concurrent calls without external synchronization will race on `0x00769E00`. Seeding via `srand(n)` overwrites `0x00769E00` directly; the default initial seed `1` yields `41` on the first call.
 * 
 * Compiler Codegen:
 * Compiled frameless with no stack allocations (`stack_delta = 0`). Modeling the upper 16-bit word (`0x00769E02`) as an aliased `extern unsigned short` prevents register forwarding of `EAX` and reproduces the exact `xor eax, eax; mov ax, ds:<addr>; and eax, 0x7fff` sequence emitted by the linked CRT object.
 */

// C Runtime pseudo-random number generator (single-threaded LCG, rand).
// g_nCrtRandSeed resides at 0x00769E00 (initial value 1);
// g_nCrtRandSeedHigh aliases its upper 16-bit word at 0x00769E02.

extern unsigned long g_nCrtRandSeed;
extern unsigned short g_nCrtRandSeedHigh;

int __cdecl CrtRand()
{
    g_nCrtRandSeed = g_nCrtRandSeed * 214013UL + 2531011UL;
    return g_nCrtRandSeedHigh & 0x7fff;
}
