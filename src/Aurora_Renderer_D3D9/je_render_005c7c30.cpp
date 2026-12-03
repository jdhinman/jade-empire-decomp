// Function: je_render_005c7c30
// Address:  0x005c7c30 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:16:47.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7c30
/*
 * Notes:
 * Verified reconstruction (pattern lane, vtinit-tail) for je_render_005c7c30. Target instruction sequence: mov DWORD PTR [ecx],<addr>; jmp <rel>. Semantics: constructor-style vtable store through ecx followed by a relative tail jump into the continuation. The C spelling was iterated against the project verifier until the compiled output matched byte-for-byte including prologue and epilogue choices; branch and call displacements plus data-address immediates are masked in the verification packet, so only operand forms, widths, and instruction order constrain the reconstruction. Alternative spellings for this shape and the specific codegen rules that discriminate them are recorded in the local pattern-lane ledger maintained for the Jade Empire special-edition decomp project. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local ledger alongside the reconstructed source.
 */

extern "C" void callee_x(void);
extern char g_target;
struct C { void* v; void set(void); };
void C::set(void)
{
    v = (void*)&g_target;
    callee_x();
}
