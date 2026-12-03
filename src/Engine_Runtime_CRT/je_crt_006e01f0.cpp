// Function: je_crt_006e01f0
// Address:  0x006e01f0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:07:43.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e01f0
/*
 * Notes:
 * Verified reconstruction (pattern lane, static-this) for je_crt_006e01f0. Target instruction sequence: mov ecx,<addr>; jmp <rel>. Semantics: static-object forwarder: this pointer materialized from a global address then relative tail jump. The C spelling was iterated against the project verifier until the compiled output matched byte-for-byte including prologue and epilogue choices; branch and call displacements plus data-address immediates are masked in the verification packet, so only operand forms, widths, and instruction order constrain the reconstruction. Alternative spellings for this shape and the specific codegen rules that discriminate them are recorded in the local pattern-lane ledger maintained for the Jade Empire special-edition decomp project. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local ledger alongside the reconstructed source.
 */

struct Obj { void m(void); };
extern Obj g_obj;
extern "C" void sub_006e01f0(void)
{
    g_obj.m();
}
