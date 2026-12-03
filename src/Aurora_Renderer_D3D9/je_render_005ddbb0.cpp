// Function: je_render_005ddbb0
// Address:  0x005ddbb0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T14:59:57.810Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddbb0
/*
 * Notes:
 * Aurora renderer resource-gate sibling of sub_005ddb50 (93 bytes, frameless): same two-identifier check via PbGet plus literal-first compare, same conditional 12-byte copy from this+0x20 to arg+0x10, same early return on second mismatch. Differs only in final setup call PbFinal(arg+0x0B, this+0x2C) versus +0x0E in the sibling, indicating a neighboring sub-field or string position variant. Same register allocation (ESI arg, EDI this) and branch layout. Practical use mirrors sibling; retarget by swapping literals and preserving offsets.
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
