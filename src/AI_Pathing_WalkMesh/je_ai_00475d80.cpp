// Function: je_ai_00475d80
// Address:  0x00475d80 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:46:46.124Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475d80
/*
 * Notes:
 * Zero-initializes a 0x28-byte object and returns the object pointer. Purpose: reset/init helper for an Item-like structure (AI_Pathing_WalkMesh TU). Inputs: this (ECX). Output: this in EAX. Invariants: all ten dwords at offsets 0x00..0x24 become zero; no allocation, no calls, no side effects beyond the stores. Edge cases: none - unconditional, no branches. Compiler quirk: the explicit 'return this' is what pins this into EAX at entry, making ECX available as the shared zero constant; without the return the compiler stores through ECX with zero in EAX.
 */

struct Item {
    int f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24;

    Item* Init();
};

Item* Item::Init()
{
    f08 = 0;
    f0c = 0;
    f00 = 0;
    f04 = 0;
    f10 = 0;
    f14 = 0;
    f18 = 0;
    f1c = 0;
    f20 = 0;
    f24 = 0;
    return this;
}
