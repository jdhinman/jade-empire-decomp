// Function: je_anim_0045ebb0
// Address:  0x0045ebb0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:52:14.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045ebb0
/*
 * Notes:
 * Animation skeleton float-key comparator (Animation_Skeleton.cpp, 31B x87 leaf, plain ret so __cdecl/free function of two pointers). Inputs: a=[esp+4], b=[esp+8], each pointing at a record whose +4 dword is a float (Vector3.y in skeleton/bone keys). Behavior: fld a->y, fcomp b->y, fnstsw/test ah,5, jp to return-+1 path; fallthrough or-eax--1 returns -1. So effectively (a->y < b->y) ? -1 : 1 with NaN/unordered falling to +1. Never returns 0. Edge cases: equal floats return +1 (not 0), NaN on either side returns +1, -0.0 vs +0.0 compares equal so +1. Role: strict-weak-order-violating but stable sort key for animation keys/channels by Y (or second channel float); callers likely qsort-like or insertion sort expecting sign only. MSVC .NET 2003 /O2 x87 idiom: fld/fcomp without fstp spill, fnstsw ax + test ah,5 + jp for unordered-<, or-eax-minus-1 for the -1 tail vs mov-eax-1 tail.
 */

#include "je_common.h"
int sub_0045ebb0(Vector3* a, Vector3* b) { if (a->y < b->y) return -1; return 1; }
