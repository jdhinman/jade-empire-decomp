// Function: je_anim_004e6110
// Address:  0x004e6110 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:30:52.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e6110
/*
 * Notes:
 * Skeleton destructor in Animation_Skeleton.cpp: releases three heap-backed member slots (at this+0x00, +0x1c, +0x68) via the safe-free helper je_render_005a1a50, in reverse construction order (0x68, 0x1c, 0x00). The SEH frame (states -1/1/0) lets the runtime unwind partially-destroyed instances if a member free throws. Each member is a Ptr wrapper whose destructor null-checks before freeing, so already-null slots are safe. Modders replacing the allocator, adding members, or changing destruction order must preserve the three offsets and reverse order; otherwise the SEH state machine and member layout break.
 */

#include "je_common.h"

void __fastcall je_render_005a1a50(void* self);

struct Ptr {
    void* p;
    ~Ptr() { je_render_005a1a50(this); }
};

struct Skeleton {
    Ptr m0;
    char pad1[0x18];
    Ptr m1c;
    char pad2[0x48];
    Ptr m68;
    ~Skeleton();
};

Skeleton::~Skeleton() {
}
