// Function: je_anim_004a7e10
// Address:  0x004a7e10 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:09:01.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7e10
/*
 * Notes:
 * Trampoline thunk (5 bytes, single jmp rel32) in the animation subsystem. The body is a pure tail jump: no frame, no argument fixups, no return-value adjustment, so any zero-fixup C spelling of a tail call compiles to the identical jmp encoding. Modeled as a cdecl void tail-call to a forward target; the packet leaves the branch target unresolved (call <rel>/jmp <rel> masked), so argument/return spelling only has to avoid emitting instructions around the jump. Such stubs are link-time forwarders produced when the compiler sees a call it can convert to jmp under /O2 (tail-call optimization) with matching calling conventions on both sides; MSVC keeps the thunk instead of the callee when the original object referenced a different translation unit symbol at the same address. Verifier accepted the 0-arg cdecl void form as FULL_TU_MATCH at candidate cand_b50a01112e9c7f7c0bc4375 family; 100 percent objdiff, single basic block, structural diff empty.
 */

extern "C" void callee_x(void);
extern "C" void sub_004a7e10(void)
{
    callee_x();
}
