// Function: je_render_0061e5b0
// Address:  0x0061e5b0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:07:59.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e5b0
/*
 * Notes:
 * Aurora renderer setup/dispatch method (thiscall, two stack args, second unused) at 0x0061e5b0. Selector a==1 path: +0x38 is a float slot also read as int bits; when bits equal sentinel 0x501502F9 it refreshes the slot from float Helper(sub->v64 at +0x64, this) which returns on x87 ST(0). Selector a==0 path: calls GetObj on sub-object at +0x8, null-checks the result, loads float at result+0x80, compares against a global float level cap with fcomp (NaN-safe: unordered jumps over the store via jp), and writes 40.0f (0x42200000) when the value is less than the cap. Both failure paths tail-merge to a shared pop-esi/ret-8 epilogue while the a==1 success path keeps its own. Offsets for modders: +0x8 child pointer, +0x38 float-or-sentinel union, +0x64 int fed to helper, result object +0x80 clamped float. Frameless: no EBP, no stack frame, single push esi.
 */

#include "je_common.h"
struct Inner {
  char _p[0x64];
  void* p64;
  void* GetPtr();
};
struct Holder2 {
  char _pad0[0x8];
  Inner* m_a;
  char _pad1[0x38-0xC];
  float m_38;
  float Helper(void* p, Holder2* h);
  void Func(int a1, int a2);
};
extern float g_limit;
void Holder2::Func(int a1, int a2) {
  (void)a2;
  if (a1 == 1) {
    if (*(int*)&m_38 == 0x501502F9) {
      m_38 = Helper(m_a->p64, this);
      return;
    }
  }
  if (a1 != 0) return;
  void* q = m_a->GetPtr();
  if (!q) return;
  float* pf = (float*)((char*)q + 0x80);
  if (*pf < g_limit) *pf = 40.0f;
}
