// Function: je_render_005ddbb0
// Address:  0x005ddbb0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:59:57.810Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddbb0
/*
 * Notes:
 * Aurora D3D9 small validation helper (je_render_005ddbb0), twin of 005ddb50: thiscall validating an associated record via GetStr plus literal-first comparator. First equality copies o+0x10 into this+0x20, second gate returns comparator code on mismatch else FinalHelper(o+0x0B,this+0x2C). The 0x0B vs 0x0E difference points to adjacent record variants or versioned layouts sharing the same destination slots (+0x20/+0x2C). Same MSVC2003 /O2 /Oy traits: this in edi, arg in esi, combined add esp,0xC for Get+Cmp pairs, lea for reusable Copy, destructive add for last-use Final.
 */

#include "je_common.h"
struct PbArg { char _q0[16]; char at10[8]; char _rest[16]; };
extern "C" const char* PbGet(const void* p);
extern "C" int PbCmp(const char* a, const char* b);
extern "C" void PbCopy(void* a, const void* b);
extern "C" void PbFinal(void* a, void* b);
struct PbCls { char pad0[64]; void Method(PbArg* a); };
void PbCls::Method(PbArg* a) {
const char* s1 = PbGet(a);
if (PbCmp("AAAA", s1) == 0) {
PbCopy(&a->at10[0], &pad0[32]);
}
const char* s2 = PbGet(a);
if (PbCmp("BBBB", s2) != 0) return;
PbFinal((char*)a + 11, &pad0[44]);
}
