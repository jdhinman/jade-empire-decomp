// Function: je_game_0068bdb0
// Address:  0x0068bdb0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:41:38.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068bdb0
/*
 * Notes:
 * Reset/reinit routine for a 5-slot BioWare logic object (likely effect/placeable or visual-node holder in BioWare_GameLogic.cpp). Zero stack args, this in ECX. Behavior: preserves field +0x17c into +0x180 (previous handle/state), clears +0x17c, raises active byte flag +0x19c to 1 and clears +0x1a0. Then iterates the inline pointer array at +0x168 (5x4 bytes, ending exactly at +0x17c) front-to-back while counting down, and for each Slot dereferences its +0x10 inner pointer to an ISetup interface and invokes virtual slot +0x18 (7th entry) with (globalData*, 1.0f, 1, 0, -1.0f, 0) — the float pair 1.0/-1.0 with int 1/0 pattern is a classic identity/disable transform or unit-scale setup. Invariants: slots[5] must be non-null with valid +0x10 inners; vtable must implement 7 entries; g_setupData global must be mapped. No return value, no failure path. For modders: hooking the +0x18 virtual or swapping slot inners changes all five sub-objects at once; the saved +0x180 copy lets you restore prior +0x17c state. Rebuild notes: keep flag as unsigned char (byte mov), keep array as Slot*[5] at +0x168, keep down-counter loop shape, keep Setup as 7th virtual with (void*,float,int,int,float,int) signature to preserve push order under MSVC2003 /O2 /Oy.
 */

#include "je_common.h"

extern int g_setupData;

struct ISetup {
  virtual void _v0();
  virtual void _v1();
  virtual void _v2();
  virtual void _v3();
  virtual void _v4();
  virtual void _v5();
  virtual void Setup(void* p, float a, int b, int c, float d, int e);
};

struct Slot {
  char _0[0x10];
  ISetup* inner;
};

class LogicObj {
public:
  char _0[0x168];
  Slot* slots[5];
  int m_17c;
  int m_180;
  char _184[0x18];
  unsigned char m_19c;
  char _19d[3];
  int m_1a0;
  void Reset();
};

void LogicObj::Reset() {
  int tmp = m_17c;
  m_19c = 1;
  m_1a0 = 0;
  m_180 = tmp;
  m_17c = 0;
  Slot** p = slots;
  for (int n = 5; n != 0; --n) {
    Slot* s = *p;
    ISetup* inner = s->inner;
    inner->Setup(&g_setupData, 1.0f, 1, 0, -1.0f, 0);
    ++p;
  }
}
