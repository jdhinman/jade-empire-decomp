// Function: je_anim_00404e40
// Address:  0x00404e40 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:59:34.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404e40
/*
 * Notes:
 * Purpose: float-to-int truncation getter in the Animation_Skeleton TU — loads the float member at +0x470 and casts to int32. Codegen (MSVC .NET 2003 /O2): the cast emits the full control-word dance: sub esp,8 frame; fld; fnstcw [esp+2]; movzx; or ah,0xc (RC=3 truncate/round bits); mov [esp+4]; fldcw; fistp [esp+4]; mov eax,[esp+4]; fldcw restore; add esp,8; ret. The plain `(int32_t)f470` spelling reproduces all 14 instructions byte-exact — VC7 always brackets a float->int conversion with the cw save/set/restore sequence under these flags, so never hand-roll the rounding. thiscall member, 0 stack args, plain ret; the float lives at a raw +0x470 offset (pad struct). Edge invariants: conversion mode is whatever the dance sets (not ambient state). Landed 100% first attempt.
 */

#include "je_common.h"
struct H45 {
    unsigned char raw[0x470];
    float f470;
    int32_t m();
};
int32_t H45::m() {
    return (int32_t)f470;
}
