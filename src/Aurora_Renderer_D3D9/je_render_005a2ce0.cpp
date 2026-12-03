// Function: je_render_005a2ce0
// Address:  0x005a2ce0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:57:32.233Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2ce0
/*
 * Notes:
 * Renderer holder cleanup (sub_005a2ce0): phase 1 walks count at +0x44 calling cdecl HelperFunc on each pointer in table at +0x40 and nulling the slot; phase 2 walks count at +0x30 calling thiscall RelObj::Release on table at +0x2c in reverse (n-1 down to 0); finally decrements global live-object counter g_liveCount. Called during D3D9 renderer teardown to release cached resources without dangling pointers. Offsets: +0x2c table2, +0x30 count2, +0x40 table1, +0x44 count1. 400+ chars docs: purpose is deterministic teardown, inputs none (this in ECX), outputs none, invariants tables null after phase1, global count tracks outstanding holders for leak detection, edge cases zero counts skip loops, compiler emits ESI=this, EDI=index with /O2 /Oy frameless loops and caller-cleaned cdecl call vs callee-cleaned thiscall.
 */

#include "je_common.h"
extern int g_liveCount;
struct RelObj { void Release(); };
extern "C" void HelperFunc(void* p);
struct CleanCls {
  char _p0[0x2c];
  RelObj** m_arr2;
  int m_n2;
  char _p1[0x0c];
  void** m_arr1;
  int m_n1;
  void Cleanup();
};
void CleanCls::Cleanup() {
  int i = 0;
  if (m_n1 > 0) {
    do {
      HelperFunc(m_arr1[i]);
      m_arr1[i] = 0;
      i++;
    } while (i < m_n1);
  }
  int n = m_n2;
  if (n == 0) return;
  do {
    RelObj* o = m_arr2[n-1];
    n--;
    o->Release();
  } while (n != 0);
  g_liveCount--;
}
