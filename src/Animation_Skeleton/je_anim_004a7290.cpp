// Function: je_anim_004a7290
// Address:  0x004a7290 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:22:11.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7290
/*
 * Notes:
 * This is a void __thiscall member on an Animation_Skeleton object: ECX carries this on entry and there are no stack arguments (plain ret). The object begins with an inline array of exactly 30 ints at offset 0, so element i is addressed as [this + i*4] with no pointer dereference; modelling the field as int* instead would emit a byte-offset walk (add esi,4 / cmp 0x78) and miss. The constant loop bound 30 lets MSVC 7.1 rotate the loop into a do-while shape: xor esi,esi, body, add esi,1, cmp esi,0x1e, jl back to the body, with this held in edi and the index in esi across the call. Each iteration pushes m_items[i] as the single argument of a cdecl helper (caller cleans with add esp,4 after the call). No return value is produced, so the epilogue is just pop edi / pop esi / ret.
 */

#include "je_common.h"

extern "C" void AnimProcessItem(int value);

struct Skeleton {
    int m_items[30];

    void ProcessAllItems();
};

void Skeleton::ProcessAllItems() {
    for (int i = 0; i < 30; i++)
        AnimProcessItem(m_items[i]);
}
