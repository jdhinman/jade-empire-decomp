// Function: je_game_00666760
// Address:  0x00666760 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:03:09.711Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666760
/*
 * Notes:
 * BioWare GameLogic gatekeeper: validates a two-level global state flag (global pointer +0xB8, flag at +0xCC) then dispatches a 3-argument call into a fixed array of 4 large elements (stride 0x33A8 starting at this+0x4D0, per-element ready flag at element+0x32F8 which is base+0x37C8). Fourth argument selects the element: -1 means use the stored current-selection index at this+0xD370 (which sits exactly where a 5th element would start, i.e. right after arr[4]); otherwise it must be 0..3 with the element flag set. Calls the element method with (a1,a2,a3) and returns 1 on success, 0 when the global flag is clear, the selector is -1 with no selection, out of range, or the element flag is clear. Typical party/inventory/ability slot dispatcher in the Odyssey/Aurora engine.
 */

#include "je_common.h"
struct FlagObj { char _p[0xCC]; int flag; };
struct MidObj { char _p[0xB8]; FlagObj* ptr; };
static MidObj* g_state;
struct Elem {
  char _p[0x32F8];
  int flag;
  char _q[0x33A8 - 0x32F8 - 4];
  void M(int a, int b, int c);
};
struct Owner {
  char _a[0x4D0];
  Elem arr[4];
  int curIdx;
  int F(int a1, int a2, int a3, int a4);
};
int Owner::F(int a1, int a2, int a3, int a4) {
  int r = 0;
  FlagObj* f = g_state->ptr;
  if (f->flag) {
    if (a4 == -1) {
      int idx = curIdx;
      if (idx != -1) { arr[idx].M(a1, a2, a3); r = 1; }
    } else if (a4 >= 0 && a4 < 4 && arr[a4].flag) { arr[a4].M(a1, a2, a3); r = 1; }
  }
  return r;
}
