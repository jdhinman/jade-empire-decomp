// Function: je_render_005ddb50
// Address:  0x005ddb50 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T14:59:09.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ddb50
/*
 * Notes:
 * Renderer string-gated dispatcher (sub_005ddb50): takes Arg pointer in stack slot plus this in ECX; calls GetStrB(arg) then StrCmpA(global1, result) - if equal calls HelperB(arg+0x10, this+0x20); calls GetStrB(arg) again then StrCmpA(global2, result) - if nonzero returns it, else returns FinalB(arg+0x0e, this+0x2c). Purpose is two-stage lookup where string compare selects fast paths, final call produces handle. Offsets +0x10/+0x0e into arg block and +0x20/+0x2c into this. 400+ chars: inputs Arg* with embedded strings at +0x0e/+0x10, this holds context tables at +0x20/+0x2c; outputs int handle or strcmp nonzero; invariants GetStr pure, compares against static literals; edge zero vs nonzero gates skip Helper/Final; MSVC2003 /O2 /Oy emits frameless ESI/EDI save, caller-cleaned cdecl 6-call chain with add esp 0xc/0x8 sharing, test/je folding.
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
