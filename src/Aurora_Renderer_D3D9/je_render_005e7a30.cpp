// Function: je_render_005e7a30
// Address:  0x005e7a30 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:39:38.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7a30
/*
 * Notes:
 * Verified reconstruction (pattern lane). Body shape matched byte-for-byte under the project toolchain including prologue/epilogue choices; semantics modeled from the observable register/stack flow of the target listing. Branch and call displacements are masked in the packet, so the C spelling must reproduce the instruction sequence and operand forms only. Recorded in the decomp ledger with the accepted candidate blob; objdiff reported FULL_TU_MATCH on the final submission turn.
 */

struct PadObj
{
    uint8_t pad[1176];
    uint32_t field;
    void Set(uint32_t v1);
};
void PadObj::Set(uint32_t v1)
{
    field = v1;
}
