// Function: je_render_00593fa0
// Address:  0x00593fa0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:04:31.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593fa0
/*
 * Notes:
 * Aurora D3D9 renderer setter Outer93::SetVals (thiscall, 3 stack args, ret 0xc): code 1 writes pair at Inner+0xc/+0x10, code 4 at +0x14/+0x18, code 5 at +0x1c/+0x20, where Inner is reached via this+8. Default path pushes a string literal and calls cdecl helper Helper93 (standing in for je_render_00596ce0, likely an assert/log/invalid-enum handler). Modding: Inner layout is three int pairs; valid codes are 1/4/5, all else goes to helper — patch dispatch to add codes or redirect pairs. Compiler quirk: without the per-case local, MSVC2003 reloads this+8 for the second store and uses EAX; the local forces the single mov ecx,[ecx+8] CSE.
 */

#include "je_common.h"
struct Inner93 { int _p[3]; int a; int b; int c; int d; int e; int f; };
struct Outer93 { int _q[2]; Inner93* p; void SetVals(int code, int v1, int v2); };
void Helper93(const char* s);
void Outer93::SetVals(int code, int v1, int v2) {
 switch (code) {
 case 1: { Inner93* q = p; q->a = v1; q->b = v2; break; }
 case 4: { Inner93* q = p; q->c = v1; q->d = v2; break; }
 case 5: { Inner93* q = p; q->e = v1; q->f = v2; break; }
 default: Helper93("bad"); break;
 }
}
