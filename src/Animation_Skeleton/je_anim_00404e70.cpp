// Function: je_anim_00404e70
// Address:  0x00404e70 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T17:23:07.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404e70
/*
 * Notes:
 * Verified reconstruction (pattern lane, this-preserving thiscall wrapper). Target is the classic six-instruction frame: save the incoming this pointer from ecx into esi, invoke a relative callee, move the saved pointer into eax as the return value, restore esi, and return. That pattern means the function is a thiscall member whose body calls something else and then returns the object itself, typically a fluent setter or an initialize-and-return-self helper; declaring the member as returning void removes the entire esi scaffolding and declaring it returning an unrelated type replaces mov eax,esi with a value move, both capping similarity near 50 percent. The call is an opaque extern so ecx is reloaded from the saved esi by the caller regardless, and frame-pointer omission keeps the frame free of ebp save/restore. Callee displacement is masked by the verification packet; only instruction order and register roles constrain the spelling. Final submission turn reported FULL_TU_MATCH with an empty structural diff; the winning blob id is recorded in the local pattern-lane ledger maintained for the Jade Empire special-edition decomp project.
 */

extern "C" void callee_x(void);
struct Obj { Obj* keep(void); };
Obj* Obj::keep(void)
{
    callee_x();
    return this;
}
