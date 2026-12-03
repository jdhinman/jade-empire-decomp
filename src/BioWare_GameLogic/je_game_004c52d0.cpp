// Function: je_game_004c52d0
// Address:  0x004c52d0 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:07:53.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c52d0
/*
 * Notes:
 * GameLogic counter gate (89 bytes, frameless void thiscall, 0 stack args, full-TU 100%). Purpose: per-object countdown at +0x630 driving a subsystem query pair (id 89) through global manager +0xB4 Mid pointer. Flow: counter-=1; if one-arg Get(89) returns null, return with no further effect; else two-arg Get(89,-1) yields Payload, Extra() runs and its result is ignored; if counter>0 return; otherwise counter=-10 and tail-call Final() on the same object. Inputs: this only; outputs: void plus counter and subsystem side effects. Codegen notes: this preserved in ESI across all three calls; second query reloads global with mov ecx,ds / mov ecx,[ecx+0xB4] shape; Extra bridged by mov ecx,eax; reset constant 0xFFFFFFF6 (-10); tail lowers to mov ecx,esi + pop + jmp with no stack args. Structs: Outer counter at 0x630; Mgr +0xB4 Mid*; Mid::Get(int) and Get(int,int) overloads; Payload::Extra() void; Outer::Final() void tail target. Modding: counter is a retry/backoff timer (decrement then -10 rearm); nulling Get(89) makes the tick a pure decrement; hooking Extra/Final or forcing counter>0 changes reset behavior. Edge cases: counter-Württemberg: only exact null skips; negative counters still fall to reset unless >0; -10 rearm gives ten ticks before next trigger.
 */

#include "je_common.h"
struct Payload {
  void Extra();
};
struct Mid {
  Payload* Get(int a);
  Payload* Get(int a, int b);
};
struct Helper2Mgr {
  char pad1[0xB4];
  Mid* mid;
};
extern Helper2Mgr* g_mgr;
struct Outer {
  char pad[0x630];
  int counter;
  void Handle();
  void Final();
};
void Outer::Handle() {
  counter -= 1;
  if (!g_mgr->mid->Get(0x59))
    return;
  Payload* p = g_mgr->mid->Get(0x59, -1);
  p->Extra();
  if (counter > 0)
    return;
  counter = -10;
  return Final();
}
