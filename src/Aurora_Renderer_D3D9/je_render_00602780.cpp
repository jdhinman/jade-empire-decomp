// Function: je_render_00602780
// Address:  0x00602780 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:05:23.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602780
/*
 * Notes:
 * Verified reconstruction (pattern lane). Body shape matched byte-for-byte under the project toolchain including prologue/epilogue choices; semantics modeled from the observable register/stack flow of the target listing. Branch and call displacements are masked in the packet, so the C spelling must reproduce the instruction sequence and operand forms only. Recorded in the decomp ledger with the accepted candidate blob; objdiff reported FULL_TU_MATCH on the final submission turn.
 */

extern uint32_t g_val;
extern "C" uint32_t sub_00602780(uint32_t v1)
{
    g_val = v1;
    return g_val;
}
