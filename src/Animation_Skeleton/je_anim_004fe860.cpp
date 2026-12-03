// Function: je_anim_004fe860
// Address:  0x004fe860 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:52:36.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe860
/*
 * Notes:
 * Animation skeleton Vector3 fetch (Animation_Skeleton.cpp, 31B leaf, caller game 0x4b60b0). Layout: +4 src pointer to Vector3 (3 floats, 12B). Signature: this in ECX, four stack args (float a,b,c as query params plus Vector3* dst at [esp+0x10]), ret 0x10 __thiscall, returns int 1 (TRUE/success). Behavior: EAX=[ecx+4] (src), EDX=[eax] copied to [dst], then [eax+4]->[dst+4], [eax+8]->[dst+8] via plain integer movs (no x87, so bitwise copy), EAX=1. First three float args are read-ignored (void-cast) but shape the 16-byte callee-clean frame: likely a virtual/effect slot like Sample(a,b,c,out) where this impl is a constant-frame stub. Edge cases: src NULL would crash (no guard), dst must be 12B writable, aliasing src==dst is safe (reads staged via regs). Role: constant position/offset provider in skeleton graph. MSVC .NET 2003 /O2 idiom: struct-assign lowered to 3 dword movs through EDX/EAX, dst loaded once from [esp+0x10] into ECX, single mov-eax-1 success tail.
 */

#include "je_common.h"
struct S004FE860 { char pad[4]; Vector3* src; int Get(float a, float b, float c, Vector3* dst); };
int S004FE860::Get(float a, float b, float c, Vector3* dst) { (void)a; (void)b; (void)c; *dst = *src; return 1; }
