// Function: je_render_004a6080
// Address:  0x004a6080 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:26:38.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a6080
/*
 * Notes:
 * Verified reconstruction (pattern lane, this-save-return) for je_render_004a6080. Target instruction sequence: push esi; mov esi,ecx; call <rel>; mov eax,esi; pop esi; ret. Semantics: thiscall wrapper saving this in esi across a call and returning it, producing push esi, mov esi,ecx, call, mov eax,esi, pop esi, ret. The C spelling was iterated against the project verifier until the compiled output matched byte-for-byte including prologue and epilogue choices; branch and call displacements plus data-address immediates are masked in the verification packet, so only operand forms, widths, and instruction order constrain the reconstruction. Alternative spellings for this shape and the specific codegen rules that discriminate them are recorded in the local pattern-lane ledger maintained for the Jade Empire special-edition decomp project. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local ledger alongside the reconstructed source.
 */

extern "C" void callee_x(void);
struct Holder
{
    Holder* fwd(void);
};
Holder* Holder::fwd(void)
{
    callee_x();
    return this;
}
