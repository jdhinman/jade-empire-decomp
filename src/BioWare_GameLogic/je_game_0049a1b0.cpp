// Function: je_game_0049a1b0
// Address:  0x0049a1b0 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:09:50.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a1b0
/*
 * Notes:
 * Purpose: GameLogic object resolver. Builds a 16-byte stack descriptor t[4] seeded with a global id and zeroes, then resolves a subsystem pointer (global+0x9c) held in ESI across calls. Calls SubSys::InitA(&t[0]) and SubSys::InitB(&t[1]); each returns nonzero on success, zero triggers early return -100. Loads Link object via global+0xa0 and checks unsigned count at +0x1ec (jbe fail on zero). Calls Builder::Build(&t[0]) with Link as this, returning ITarget pointer; null triggers -100. On success invokes virtual slot 22 (offset 0x58) as tgt->DoIt(&t[1], 0) reusing the slot InitB filled, then returns 0. Calling convention is thiscall method with 2 ignored stack args (ret 8, this/args unused, ECX overwritten). Frame is ESP-relative (sub esp,0x10, no EBP) with ESI saved. Compiler quirk: xor-zero at prologue reused for final push-0 path in sibling function; here array int t[4] forces full 16B frame even though t[2]/t[3] stay zero padding, and positive-if form controls block layout so all four failures share one epilogue fail block.
 */

#include "je_common.h"
struct SubSys {
  int InitA(int* p);
  int InitB(int* p);
};
struct Holder {
  int m_pad[39];
  SubSys* m_sub;
};
struct Link {
  unsigned int m_pad[123];
  unsigned int m_count;
};
struct G3 {
  int m_pad[40];
  Link* m_link;
};
extern int g_first;
extern Holder* g_holder;
extern G3* g_inner;
struct ITarget {
  virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03();
  virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
  virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11();
  virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
  virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
  virtual void f20(); virtual void f21();
  virtual int DoIt(int* p, int v);
};
struct Builder {
  ITarget* Build(int* p);
};
struct MyCls {
  int Method(int a, int b);
};
int MyCls::Method(int a, int b) {
  int t[4];
  t[0] = g_first;
  t[1] = 0;
  t[2] = 0;
  t[3] = 0;
  SubSys* s = g_holder->m_sub;
  if (!s->InitA(t))
    return -100;
  if (!s->InitB(&t[1]))
    return -100;
  Link* m = g_inner->m_link;
  if (m->m_count <= 0u)
    return -100;
  ITarget* tgt = ((Builder*)m)->Build(t);
  if (tgt) {
    tgt->DoIt(&t[1], 0);
    return 0;
  }
  return -100;
}
