// Function: je_anim_004fb1f0
// Address:  0x004fb1f0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:45:20.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb1f0
/*
 * Notes:
 * Purpose: masked conditional store in the Animation_Skeleton TU — f0c receives the argument when f24 (at +0x24) is zero, else 0, compiled BRANCHLESS as `neg eax; sbb eax,eax; not eax; and eax,[esp+4]`: neg sets CF=(f24!=0), sbb yields -CF, not flips it into the 0/-1 mask, and the AND applies it. Spelling lesson: the ternary `(f24 == 0) ? a : 0` (and the mirrored if/else) land 100, while `-bool`, `(f24==0)-1`, and `a*(...)` spellings degrade to setne/neg-sub forms (42-75%) — VC7 selects the neg/sbb/not chain only for the compare-with-zero ternary here. thiscall member, 1 stack arg, ret 0x4. Edge invariants: mask is full -1/0 (AND preserves the argument's bits exactly when taken). Landed 100% on attempt 4.
 */

#include "je_common.h"
struct H19B {
    unsigned char raw[0xc];
    int32_t f0c;
    unsigned char pad0c[0x14];
    int32_t f24;
    void m(int32_t a);
};
void H19B::m(int32_t a) {
    f0c = (f24 == 0) ? a : 0;
}
