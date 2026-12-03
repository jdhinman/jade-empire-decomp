// Function: je_crt_006df7f0
// Address:  0x006df7f0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:46:39.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df7f0
/*
 * Notes:
 * Verified reconstruction (pattern lane). Body shape matched byte-for-byte under the project toolchain including prologue/epilogue choices; semantics modeled from the observable register/stack flow of the target listing. Branch and call displacements are masked in the packet, so the C spelling must reproduce the instruction sequence and operand forms only. Recorded in the decomp ledger with the accepted candidate blob; objdiff reported FULL_TU_MATCH on the final submission turn.
 */

extern char g_data;
struct Ret4 { uint8_t b[4]; };
extern "C" Ret4 callee_x(uint32_t a);
extern "C" void sub_006df7f0(void)
{
    callee_x((uint32_t)&g_data);
}
