// Function: je_render_005ddb50
// Address:  0x005ddb50 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:59:09.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddb50
/*
 * Notes:
 * Aurora D3D9 small validation helper (je_render_005ddb50): thiscall taking an associated record pointer. It resolves a string via GetStr helper (likely resource name/tag), compares against two expected literals with literal-first comparator, optionally copies a 0x10-offset field block into this+0x20 on first match, then resolves again and either returns the non-zero comparator code or finalizes via FinalHelper(o+0x0E,this+0x2C). Offsets suggest compact record structs with string key at +0x0, payload at +0x10/+0x0E, and destination slots at +0x20/+0x2C. Early-out on second mismatch propagates the comparison result, typical BioWare resource-lookup-or-validate idiom. Codegen notes: MSVC2003 /O2 /Oy keeps this in edi and arg in esi across 6 cdecl calls, combines Get+Cmp cleanup into single add esp,0xC, uses lea for reusable Copy args and destructive add for last-use Final args.
 */

#include "je_common.h"
#include <string.h>
extern const char g_s1[];
extern const char g_s2[];
extern "C" int StrCmpA(const char* a, const char* b);
struct ArgB { char d[0x14]; };
extern "C" char* GetStrB(ArgB* a);
extern "C" void HelperB(void* a10, void* t20);
extern "C" int FinalB(void* ae, void* t2c);
struct ClsB {
  char _p[0x30];
  int Foo(ArgB* a);
};
int ClsB::Foo(ArgB* a) {
  char* t1 = GetStrB(a);
  if (StrCmpA(g_s1, t1) == 0) {
    HelperB((char*)a + 0x10, (char*)this + 0x20);
  }
  char* t2 = GetStrB(a);
  int r = StrCmpA(g_s2, t2);
  if (r != 0) return r;
  return FinalB((char*)a + 0x0e, (char*)this + 0x2c);
}
