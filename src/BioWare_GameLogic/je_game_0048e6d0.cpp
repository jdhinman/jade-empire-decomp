// Function: je_game_0048e6d0
// Address:  0x0048e6d0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:03:51.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e6d0
/*
 * Notes:
 * Gameplay/GameLogic stdcall helper (80 bytes, frameless, uses x87, full-TU 100%). Purpose: fetch an integer gameplay parameter from the subsystem object at global+0x9C, convert to float, validate via second check. Inputs: two legacy stack args (unused, kept for ret 0x8 signature compatibility); working state is one int tmp plus one float tmp in the 8-byte local frame. Outputs: -100 fetch failed, 0 validation passed, -99 validation failed, letting callers distinguish fetch vs validation failure. Codegen notes: MSVC2003 /Oy omits EBP; helper held in ESI across both calls; first thiscall passes &tmp (lea ecx,[esp+4] pattern); conversion is fild DWORD/fstp DWORD pair; second thiscall passes float bits as stack DWORD; tail neg/sbb/and 0x63/add -99 is the canonical (cond ? 0 : -99) expansion. Structs: manager with 0x9C padding then GameHelper* helper; helper methods GetInt(int*) and CheckFloat(float) are __thiscall (this in ECX). Modding: hook/replace GetInt to spoof parameters, CheckFloat to force pass/fail; watch return codes to trace quest/script validation paths. Edge cases: zero-fetch short-circuits before conversion; x87 conversion exact for int range; any nonzero second result counts as pass.
 */

#include "je_common.h"
struct GameHelper {
  int GetInt(int* out);
  int CheckFloat(float v);
};
struct GameMgr {
  char pad[0x9C];
  GameHelper* helper;
};
extern GameMgr* g_gameMgr;
int __stdcall TargetFunc(int a1, int a2) {
  GameHelper* h = g_gameMgr->helper;
  int tmp;
  float f;
  if (!h->GetInt(&tmp))
    return -100;
  f = (float)tmp;
  return h->CheckFloat(f) ? 0 : -99;
}
