// Function: je_game_0041e860
// Address:  0x0041e860 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:15:31.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e860
/*
 * Notes:
 * Verified reconstruction (pattern lane, constant-address member store with tail call). Target is exactly two instructions: store a fixed image absolute address through the thiscall this pointer held in ecx, then jump to a relative target with no return. The discriminator between a constant and a data address in the store operand is the C++ expression type: assigning an integer literal emits the immediate form, while assigning the address of another static object makes the compiler fold the relocation into mov DWORD PTR [ecx],<addr>, and because the store is the first side effect of a thiscall member function, no prologue is needed under the frame-pointer-omission defaults of the project flags. The following call becomes a true tail jump because the member function returns nothing and nothing follows the call; earlier spellings with an integer member capped similarity at 50 percent on precisely this store line, and constructor-based spellings added esi-save scaffolding that the target never shows. Address immediates and jump displacements are masked by the verification packet, so only operand forms constrain the spelling. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local pattern-lane ledger maintained for the Jade Empire special-edition decomp project.
 */

extern "C" void callee_x(void);
extern char g_target;
struct C { void* v; void set(void); };
void C::set(void)
{
    v = (void*)&g_target;
    callee_x();
}
