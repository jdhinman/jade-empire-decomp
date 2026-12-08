// Function: je_anim_00537ff0
// Address:  0x00537ff0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:30:01.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00537ff0
/*
 * Notes:
 * CThreeState::HasAnyState is a frameless __thiscall predicate that reports whether any of three consecutive 32-bit state fields is non-zero. Calling convention: this in ECX, no stack arguments, no frame pointer (the function never touches ESP), boolean result in EAX/AL. Layout: fields at 0x0, 0x4 and 0x8, all treated as plain int flags, with no vptr read and no pointer chasing, so the object can be treated as a pure POD here. Codegen: VC7.1 emits one 'cmp dword [ecx+offset],0' per operand and a short jne to a single shared true block that does 'mov eax,1; ret'; the false value 'xor eax,eax' is materialized on the fallthrough path just before the first ret. Writing the body as a short-circuit || chain is what produces that shared block. A bitwise OR of the three loads would fuse them into one instruction sequence, and 'if (cond) return true; return false;' with the true branch inline would duplicate the mov eax,1/ret block, so both are wrong shapes. The /G7 tuning pass is decisive here: with the default /O2 pass the compiler arranges the zero test differently, and only /G7 reproduces the target scheduling. Engine role: a cheap 'is anything set' query on a small three-slot state record (typical of animation/skeleton bookkeeping), used by callers such as the CRT-side helper at 0x0053a2b0 that guards work on empty state.
 */

struct CThreeState {
    int m_nFirst;    // +0x0
    int m_nSecond;   // +0x4
    int m_nThird;    // +0x8

    bool HasAnyState() const;
};

bool CThreeState::HasAnyState() const {
    return m_nFirst != 0 || m_nSecond != 0 || m_nThird != 0;
}
