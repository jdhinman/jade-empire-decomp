// Function: je_ui_00586b90
// Address:  0x00586b90 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:04:54.334Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586b90
/*
 * Notes:
 * UI menu/event dispatcher (89 bytes, frameless thiscall, ret 0x8, full-TU 100%). Purpose: route a menu or dialog event code carried in the second stack arg into the embedded UI sub-object at +0x2C4 via its 7th virtual method (vtable offset 0x18). Behavior: codes 1 and 3 forward as DoIt(25,1); codes -1 and -3 forward as DoIt(13,1); any other code returns silently with no call. Inputs: this in ECX, two stack slots where only the second is read; both slots are overwritten with the tail-call arguments before the jmp. Outputs: void; the tail jmp returns directly to our caller. Codegen notes: MSVC2003 /O2 /Oy emits no frame, a four-cmp je/jne chain for the sparse code set, add ecx,0x2C4 to rebase this to the embedded Inner, mov DWORD [esp+4]/[esp+8] to set tail args, and jmp [eax/edx+0x18] as the tail call. Structs: Outer holds 0x2C4 bytes of header/state then an embedded Inner object (not pointer); Inner vtable index 6 is the routed handler taking (int,int). Modding: override or hook Inner vtable slot 6 to remap menu actions; constants 25 vs 13 select the two action families while second param is always 1; unknown codes are deliberate no-ops. Edge cases: exact equality only (1,3,-1,-3); 0/2 and all other values do nothing; tail call preserves stack so callee cleans 8 bytes.
 */

#include "je_common.h"
struct Inner {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void DoIt(int a, int b);
};
struct Outer {
  char pad[0x2C4];
  Inner inner;
  void Handle(int a1, int code);
};
void Outer::Handle(int a1, int code) {
  if (code == 1 || code == 3) {
    inner.DoIt(0x19, 1);
  } else if (code == -1 || code == -3) {
    inner.DoIt(0xD, 1);
  }
}
